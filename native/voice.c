/*
 * The ear of Blocks: records from the microphone, finds the parts where somebody speaks, and has the
 * speech model on this Mac write them down. Runs as a process of its own, `blocks --voice-engine FOLDER`,
 * so that the gigabyte the model takes comes and goes with it. See voice.blood for the other side.
 *
 * Lines in:   start N talk   records until `stop`, and gives text after each pause
 *             start N ask    records until the person is silent
 *             stop           ends the recording and still writes down what was said
 *             cancel N       ends it and drops everything
 * Lines out, parted by tabs:
 *             ask N          macOS is asking the person for the microphone
 *             hear N         the microphone runs
 *             level N 0..100
 *             off N          the microphone is closed, and words may still come
 *             text N LANGUAGE WORDS
 *             done N         nothing more comes for N
 *             fail N mic|none|model
 *
 * No sound is ever written to disk or sent anywhere.
 */
#include <AudioToolbox/AudioToolbox.h>
#include <dlfcn.h>
#include <math.h>
#include <objc/message.h>
#include <objc/runtime.h>
#include <pthread.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/sysctl.h>
#include <sys/time.h>
#include <unistd.h>
#include "qwen_asr.h"
#include "qwen_asr_kernels.h"

#define RATE 16000
#define FRAME 320                    /* 20 ms */
#define LEAD 15                      /* frames kept from before the speech began */
#define LONGEST (28 * RATE)          /* a part is never longer than this */
#define PAUSE_TALK 55                /* frames of silence that end a part */
#define PAUSE_ASK 75
#define NOBODY 400                   /* frames without any speech after which a question is given up */
#define LEAST 5                      /* frames of speech that a part needs, or it was a click */
#define TAIL 12                      /* frames still taken after `stop` */
#define IDLE_S 600                   /* the model leaves memory after this long */
#define BUFS 4

typedef struct part { struct part *next; int run; float *s; int n; } part;   /* without sound: the end of a run */

static pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER, out_lock = PTHREAD_MUTEX_INITIALIZER;
static pthread_cond_t wake = PTHREAD_COND_INITIALIZER;

static struct {
    int run, on, ask, tail, heard;   /* the recording that runs */
    int closing;                     /* the microphone still has to be closed */
    int dropped;                     /* runs up to this one are not wanted any more */
    int busy;                        /* the run the model works on */
    long beats;                      /* grows with every bit of sound */
    float frame[FRAME]; int in_frame;
    float *buf; int n, cap;          /* the part so far, or the lead of the next one */
    int speech, quiet, silence, since, talking;
    float floor;
    part *first, *last;
    int want_model;
} st;

static qwen_ctx_t *model;
static const char *folder;
static AudioQueueRef mic;
static pthread_t feeder;
static volatile int feeding;

static void say(const char *f, ...) {
    va_list a;
    va_start(a, f);
    char *line = NULL;
    int n = vasprintf(&line, f, a);
    va_end(a);
    if (n < 0) return;
    pthread_mutex_lock(&out_lock);
    for (int at = 0; at < n;) {
        ssize_t k = write(1, line + at, (size_t)(n - at));
        if (k <= 0) _exit(0);        /* nobody listens any more */
        at += (int)k;
    }
    pthread_mutex_unlock(&out_lock);
    free(line);
}

/* --- Finding speech. All of this runs with `lock` held. ------------------------------------------- */

static void push_part(int run, float *s, int n) {
    part *p = calloc(1, sizeof *p);
    if (!p) { free(s); return; }
    p->run = run; p->s = s; p->n = n;
    if (st.last) st.last->next = p; else st.first = p;
    st.last = p;
    pthread_cond_broadcast(&wake);
}

static void keep(const float *s, int n) {
    if (st.n + n > st.cap) {
        int cap = st.cap ? st.cap : RATE * 4;
        while (cap < st.n + n) cap *= 2;
        float *b = realloc(st.buf, (size_t)cap * sizeof(float));
        if (!b) return;
        st.buf = b; st.cap = cap;
    }
    memcpy(st.buf + st.n, s, (size_t)n * sizeof(float));
    st.n += n;
}

/* Hands the first `n` samples to the model and keeps the rest. */
static void cut(int n) {
    if (st.speech >= LEAST && n > 0) {
        float *s = malloc((size_t)n * sizeof(float));
        if (s) { memcpy(s, st.buf, (size_t)n * sizeof(float)); push_part(st.run, s, n); }
    }
    st.n -= n;
    memmove(st.buf, st.buf + n, (size_t)st.n * sizeof(float));
    st.speech = 0; st.silence = 0;
}

/* The quietest place in the last six seconds, so that a long part isn't cut in a word. */
static int quietest(void) {
    int best = st.n;
    float least = 1e9f;
    for (int at = st.n - 6 * RATE; at + 1600 <= st.n; at += 160) {
        if (at < 0) continue;
        float e = 0;
        for (int i = 0; i < 1600; i++) e += st.buf[at + i] * st.buf[at + i];
        if (e < least) { least = e; best = at + 800; }
    }
    return best;
}

static void end_run(void) {
    if (!st.on) return;
    if (st.talking) cut(st.n);
    st.on = 0; st.closing = 1; st.n = 0;
    push_part(st.run, NULL, 0);
}

static void on_frame(const float *f) {
    float e = 0;
    for (int i = 0; i < FRAME; i++) e += f[i] * f[i];
    float rms = sqrtf(e / FRAME);
    /* The noise of the room: follows quiet at once and rises slowly, so that speech stands out from it. */
    if (rms < st.floor) st.floor += (rms - st.floor) * 0.3f; else st.floor *= 1.001f;
    if (st.floor < 0.0002f) st.floor = 0.0002f;
    if (st.floor > 0.008f) st.floor = 0.008f;
    /* A word may end more softly than it begins. A part without words does no harm: the model gives nothing for it. */
    float gate = st.floor * (st.talking ? 2.0f : 2.8f);
    if (gate < 0.0025f) gate = 0.0025f;
    int loud = rms > gate;

    keep(f, FRAME);
    st.since++;
    if (loud) { st.speech++; st.silence = 0; st.heard = 1; } else st.silence++;
    if (!st.talking) {
        if (loud && st.speech >= 2) st.talking = 1;
        else {
            if (st.silence > 10) st.speech = 0;
            int most = LEAD * FRAME;
            if (st.n > most) { memmove(st.buf, st.buf + st.n - most, (size_t)most * sizeof(float)); st.n = most; }
        }
    } else if (st.silence >= (st.ask ? PAUSE_ASK : PAUSE_TALK)) {
        int real = st.speech >= LEAST;
        /* Most of the pause is left out: the model needs none of it. */
        int n = st.n - (st.silence - 15) * FRAME;
        cut(n > 0 ? n : st.n);
        st.talking = 0;
        if (st.ask && real) { say("level\t%d\t0\n", st.run); end_run(); return; }
        if (!real) st.heard = 0;
    } else if (st.n >= LONGEST) {
        cut(quietest());
        st.speech = LEAST;           /* what is left goes on with the same words */
    }
    if (st.since % 4 == 0) {
        float db = 20.0f * log10f(rms + 1e-6f);
        int l = (int)((db + 55.0f) * 1.9f);
        say("level\t%d\t%d\n", st.run, l < 0 ? 0 : l > 100 ? 100 : l);
    }
    if (st.ask && !st.heard && st.since >= NOBODY) end_run();
    if (st.on && st.tail > 0 && --st.tail == 0) end_run();
}

static void on_sound(const float *s, int n) {
    pthread_mutex_lock(&lock);
    st.beats++;
    if (st.on && st.beats == 1) say("hear\t%d\n", st.run);
    for (int i = 0; i < n && st.on; i++) {
        st.frame[st.in_frame++] = s[i];
        if (st.in_frame == FRAME) { st.in_frame = 0; on_frame(st.frame); }
    }
    pthread_mutex_unlock(&lock);
}

/* --- The microphone ------------------------------------------------------------------------------- */

static void heard(void *u, AudioQueueRef q, AudioQueueBufferRef b, const AudioTimeStamp *t, UInt32 k, const AudioStreamPacketDescription *d) {
    (void)u; (void)t; (void)k; (void)d;
    on_sound((const float *)b->mAudioData, (int)(b->mAudioDataByteSize / sizeof(float)));
    AudioQueueEnqueueBuffer(q, b, 0, NULL);
}

/* 3 when Blocks may use the microphone, 0 when it wasn't asked yet, else refused. */
static long may_hear(int run) {
    if (!dlopen("/System/Library/Frameworks/AVFoundation.framework/AVFoundation", RTLD_LAZY)) return 3;
    Class c = objc_getClass("AVCaptureDevice");
    if (!c) return 3;
    id kind = ((id (*)(Class, SEL, const char *))objc_msgSend)(objc_getClass("NSString"), sel_registerName("stringWithUTF8String:"), "soun");
    long now = ((long (*)(Class, SEL, id))objc_msgSend)(c, sel_registerName("authorizationStatusForMediaType:"), kind);
    if (now != 0) return now;
    say("ask\t%d\n", run);
    static int answer;
    answer = 0;
    ((void (*)(Class, SEL, id, void (^)(BOOL)))objc_msgSend)(c, sel_registerName("requestAccessForMediaType:completionHandler:"), kind, ^(BOOL yes) {
        pthread_mutex_lock(&lock);
        answer = yes ? 1 : 2;
        pthread_cond_broadcast(&wake);
        pthread_mutex_unlock(&lock);
    });
    pthread_mutex_lock(&lock);
    while (!answer && st.dropped < run) pthread_cond_wait(&wake, &lock);
    long got = answer == 1 ? 3 : 2;
    pthread_mutex_unlock(&lock);
    return got;
}

static int open_mic(void) {
    AudioStreamBasicDescription f = {0};
    f.mSampleRate = RATE;
    f.mFormatID = kAudioFormatLinearPCM;
    f.mFormatFlags = kAudioFormatFlagIsFloat | kAudioFormatFlagIsPacked;
    f.mBitsPerChannel = 32; f.mChannelsPerFrame = 1; f.mFramesPerPacket = 1;
    f.mBytesPerFrame = 4; f.mBytesPerPacket = 4;
    if (AudioQueueNewInput(&f, heard, NULL, NULL, NULL, 0, &mic) != 0) { mic = NULL; return 0; }
    for (int i = 0; i < BUFS; i++) {
        AudioQueueBufferRef b;
        if (AudioQueueAllocateBuffer(mic, RATE / 20 * 4, &b) != 0 || AudioQueueEnqueueBuffer(mic, b, 0, NULL) != 0) break;
    }
    if (AudioQueueStart(mic, NULL) == 0) return 1;
    AudioQueueDispose(mic, true);
    mic = NULL;
    return 0;
}

/* For tests: a file with sound in place of the microphone, eight times as fast, and then silence. */
static void *feed(void *path) {
    int n = 0, at = 0;
    float *s = NULL;
    FILE *f = fopen(path, "rb");
    if (f) {
        fseek(f, 0, SEEK_END);
        n = (int)((ftell(f) - 44) / 2);
        fseek(f, 44, SEEK_SET);
        short *raw = malloc((size_t)(n > 0 ? n : 1) * 2);
        s = malloc((size_t)(n > 0 ? n : 1) * sizeof(float));
        n = (int)fread(raw, 2, (size_t)(n > 0 ? n : 0), f);
        for (int i = 0; i < n; i++) s[i] = raw[i] / 32768.0f;
        free(raw);
        fclose(f);
    }
    float bit[800];
    while (feeding) {
        for (int i = 0; i < 800; i++) bit[i] = at < n ? s[at++] : 0.0f;
        on_sound(bit, 800);
        usleep(6250);
    }
    free(s);
    return NULL;
}

/* Closes the microphone when a run ends: that can't be done from where the sound comes in. */
static void *closer(void *u) {
    (void)u;
    pthread_mutex_lock(&lock);
    long beats = -1;
    int still = 0;
    while (1) {
        if (!st.closing) {
            struct timeval now; gettimeofday(&now, NULL);
            struct timespec to = { now.tv_sec + 1, now.tv_usec * 1000 };
            int late = pthread_cond_timedwait(&wake, &lock, &to) != 0;
            /* A microphone that was unplugged gives no sound and no error. */
            if (st.on && late) {
                still = st.beats == beats ? still + 1 : 0;
                if (still >= 3) { still = 0; if (st.beats == 0) { say("fail\t%d\tnone\n", st.run); st.dropped = st.run; } end_run(); }
            } else if (!st.on) still = 0;
            beats = st.beats;
            continue;
        }
        int run = st.run;
        pthread_mutex_unlock(&lock);
        if (mic) { AudioQueueStop(mic, true); AudioQueueDispose(mic, true); mic = NULL; }
        if (feeding) { feeding = 0; pthread_join(feeder, NULL); }
        say("off\t%d\n", run);
        pthread_mutex_lock(&lock);
        st.closing = 0;
        pthread_cond_broadcast(&wake);
    }
    return NULL;
}

/* --- Writing down --------------------------------------------------------------------------------- */

static int cores(void) {
    int n = 0;
    size_t len = sizeof n;
    if (sysctlbyname("hw.perflevel0.physicalcpu", &n, &len, NULL, 0) != 0 || n < 1) n = qwen_get_num_cpus();
    return n > 8 ? 8 : n;
}

static void write_down(part *p) {
    char *text = qwen_transcribe_audio(model, p->s, p->n);
    pthread_mutex_lock(&lock);
    int wanted = p->run > st.dropped;
    pthread_mutex_unlock(&lock);
    if (text && *text && wanted) {
        const char *lang = model->language;
        if (!strncmp(lang, "language", 8)) lang += 8;
        while (*lang == ' ') lang++;
        char name[64];
        snprintf(name, sizeof name, "%s", *lang ? lang : "None");
        for (char *c = name; *c; c++) if ((unsigned char)*c < ' ') *c = ' ';
        for (char *c = text; *c; c++) if ((unsigned char)*c < ' ') *c = ' ';
        say("text\t%d\t%s\t%s\n", p->run, name, text);
    }
    free(text);
}

static void *writer(void *u) {
    (void)u;
    pthread_mutex_lock(&lock);
    time_t used = time(NULL);
    while (1) {
        if (st.want_model && !model) {
            pthread_mutex_unlock(&lock);
            qwen_ctx_t *m = qwen_load(folder);
            pthread_mutex_lock(&lock);
            model = m;
            used = time(NULL);
            if (!m) {
                say("fail\t%d\tmodel\n", st.run);
                st.dropped = st.run;
                end_run();
            }
            st.want_model = 0;
        }
        part *p = st.first;
        if (!p) {
            if (st.on) used = time(NULL);
            if (model && time(NULL) - used >= IDLE_S) { qwen_free(model); model = NULL; }
            struct timeval now; gettimeofday(&now, NULL);
            struct timespec to = { now.tv_sec + 30, now.tv_usec * 1000 };
            if (!st.want_model || model) pthread_cond_timedwait(&wake, &lock, &to);
            continue;
        }
        st.first = p->next;
        if (!st.first) st.last = NULL;
        if (p->run > st.dropped) {
            if (p->s && model) {
                st.busy = p->run;
                model->halt = 0;
                pthread_mutex_unlock(&lock);
                write_down(p);
                pthread_mutex_lock(&lock);
                st.busy = 0;
            } else if (!p->s) say("done\t%d\n", p->run);
        }
        used = time(NULL);
        free(p->s);
        free(p);
    }
    return NULL;
}

/* --- What Blocks asks for ------------------------------------------------------------------------- */

/* With `lock` held. */
static void drop_all(int run) {
    st.dropped = run;
    if (model && st.busy && st.busy <= run) model->halt = 1;
    if (st.on) { st.talking = 0; end_run(); }
    pthread_cond_broadcast(&wake);
}

typedef struct { int run, ask; const char *sound; } order;

static void *start(void *u) {
    order o = *(order *)u;
    free(u);
    pthread_mutex_lock(&lock);
    while (st.closing || st.on) pthread_cond_wait(&wake, &lock);
    if (o.run <= st.dropped) { pthread_mutex_unlock(&lock); return NULL; }
    st.want_model = !model;
    pthread_cond_broadcast(&wake);
    pthread_mutex_unlock(&lock);

    if (!o.sound && may_hear(o.run) != 3) { say("fail\t%d\tmic\n", o.run); return NULL; }

    pthread_mutex_lock(&lock);
    if (o.run <= st.dropped) { pthread_mutex_unlock(&lock); return NULL; }
    st.run = o.run; st.ask = o.ask; st.on = 1; st.tail = 0; st.heard = 0; st.beats = 0;
    st.in_frame = 0; st.n = 0; st.speech = 0; st.silence = 0; st.since = 0; st.talking = 0;
    st.floor = 0.0015f;
    pthread_mutex_unlock(&lock);
    int ok = 1;
    if (o.sound) { feeding = 1; ok = pthread_create(&feeder, NULL, feed, (void *)o.sound) == 0; if (!ok) feeding = 0; }
    else ok = open_mic();
    if (!ok) {
        say("fail\t%d\tnone\n", o.run);
        pthread_mutex_lock(&lock);
        if (st.run == o.run) drop_all(o.run);
        pthread_mutex_unlock(&lock);
    }
    return NULL;
}

/* `sound` is for tests; empty for the microphone. */
int blocks_voice_run(const char *dir, const char *sound) {
    folder = dir;
    qwen_set_threads(cores());
    pthread_t a, b;
    if (pthread_create(&a, NULL, closer, NULL) || pthread_create(&b, NULL, writer, NULL)) return 1;
    char line[128];
    while (fgets(line, sizeof line, stdin)) {
        int run = 0;
        char how[16] = "";
        if (sscanf(line, "start %d %15s", &run, how) == 2) {
            order *o = malloc(sizeof *o);
            if (!o) continue;
            o->run = run; o->ask = !strcmp(how, "ask"); o->sound = sound && *sound ? sound : NULL;
            pthread_mutex_lock(&lock);
            drop_all(run - 1);
            pthread_mutex_unlock(&lock);
            pthread_t t;
            if (pthread_create(&t, NULL, start, o) == 0) pthread_detach(t); else free(o);
        } else if (!strncmp(line, "stop", 4)) {
            pthread_mutex_lock(&lock);
            if (st.on && !st.tail) st.tail = TAIL;
            pthread_mutex_unlock(&lock);
        } else if (sscanf(line, "cancel %d", &run) == 1) {
            pthread_mutex_lock(&lock);
            drop_all(run);
            pthread_mutex_unlock(&lock);
        }
    }
    _exit(0);
}
