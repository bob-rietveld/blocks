/*
 * Draws parts of the pages of a PDF as pictures, for the figures in a document that is imported. Runs as a process of its own,
 * `blocks --cut-pdf FILE FOLDER CUTS`, so that a file that macOS chokes on doesn't take Blocks with it. See intake.blood.
 *
 * `cuts` has a line for each part: its number, its page counted from 1, how far it is from the left and the bottom of the page,
 * its width and height, and the width and height of the page, in points. Each becomes NUMBER.png in the folder.
 */
#include <CoreGraphics/CoreGraphics.h>
#include <ImageIO/ImageIO.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

/* As sharp as print on a page, but never more than this many dots along a side. */
#define SHARP 3.0
#define MOST 3000.0
/* Seconds for all of a document. What is drawn by then is kept. */
#define LONGEST 60

static int save(CGImageRef image, const char *dir, unsigned number) {
    char path[4096], part[4096];
    if (snprintf(path, sizeof path, "%s/%u.png", dir, number) >= (int)sizeof path) return 0;
    if (snprintf(part, sizeof part, "%s/%u.part", dir, number) >= (int)sizeof part) return 0;
    CFURLRef url = CFURLCreateFromFileSystemRepresentation(NULL, (const UInt8 *)part, (CFIndex)strlen(part), false);
    if (!url) return 0;
    CGImageDestinationRef to = CGImageDestinationCreateWithURL(url, CFSTR("public.png"), 1, NULL);
    CFRelease(url);
    if (!to) return 0;
    CGImageDestinationAddImage(to, image, NULL);
    int ok = CGImageDestinationFinalize(to);
    CFRelease(to);
    /* It only gets its name when it is whole. */
    return ok && rename(part, path) == 0;
}

int blocks_cut_pdf(const char *file, const char *dir, const char *cuts) {
    alarm(LONGEST);
    CFURLRef url = CFURLCreateFromFileSystemRepresentation(NULL, (const UInt8 *)file, (CFIndex)strlen(file), false);
    if (!url) return 1;
    CGPDFDocumentRef pdf = CGPDFDocumentCreateWithURL(url);
    CFRelease(url);
    if (!pdf) return 1;
    CGColorSpaceRef colors = CGColorSpaceCreateWithName(kCGColorSpaceSRGB);
    int missed = 0;
    for (const char *line = cuts; line && *line; line = strchr(line, '\n') ? strchr(line, '\n') + 1 : NULL) {
        unsigned number, at;
        double x, y, w, h, wide, tall;
        if (sscanf(line, "%u %u %lf %lf %lf %lf %lf %lf", &number, &at, &x, &y, &w, &h, &wide, &tall) != 8) continue;
        CGPDFPageRef page = CGPDFDocumentGetPage(pdf, at);
        if (!page || !(w >= 1 && h >= 1 && w < 20000 && h < 20000 && wide >= 1 && tall >= 1)) { missed++; continue; }
        double by = fmin(SHARP, fmin(MOST / w, MOST / h));
        size_t dots_x = (size_t)fmax(1, ceil(w * by)), dots_y = (size_t)fmax(1, ceil(h * by));
        CGContextRef to = CGBitmapContextCreate(NULL, dots_x, dots_y, 8, 0, colors, (CGBitmapInfo)kCGImageAlphaNoneSkipLast);
        if (!to) { missed++; continue; }
        CGContextSetRGBFillColor(to, 1, 1, 1, 1);
        CGContextFillRect(to, CGRectMake(0, 0, dots_x, dots_y));
        CGContextSetInterpolationQuality(to, kCGInterpolationHigh);
        CGContextScaleCTM(to, by, by);
        CGContextTranslateCTM(to, -x, -y);
        /* Turns the page the way it is shown, with its own corner at zero. */
        CGContextConcatCTM(to, CGPDFPageGetDrawingTransform(page, kCGPDFCropBox, CGRectMake(0, 0, wide, tall), 0, true));
        CGContextClipToRect(to, CGPDFPageGetBoxRect(page, kCGPDFCropBox));
        CGContextDrawPDFPage(to, page);
        CGImageRef image = CGBitmapContextCreateImage(to);
        CGContextRelease(to);
        if (!image || !save(image, dir, number)) missed++;
        if (image) CGImageRelease(image);
    }
    CGColorSpaceRelease(colors);
    CGPDFDocumentRelease(pdf);
    return missed ? 2 : 0;
}
