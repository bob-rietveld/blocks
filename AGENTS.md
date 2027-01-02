This is a Blood package (`package.blood` + `.blood` files).
Run `blood guide` for syntax/laws, `blood guide std` for typed stdlib signatures, and `blood guide list` for all topics.
Run `blood check` and `blood test` after edits (both auto-sync disk).

## Testing without a window

The built program plays a script when it is started like this, and saves a picture of the end:

    BLOCKS_FOLDER=/tmp/pages Blocks.app/Contents/MacOS/blocks --headless-render out.png --frames 9 'text /head' 'key enter' 'text Hello'

`play.blood` lists the lines a script can have. Always set `BLOCKS_FOLDER`, or the script edits the real pages in
`~/Library/Application Support/Blocks`. `BLOCKS_TEST_URL` and `BLOCKS_TEST_KEY` together replace the Claude service and the
key with a local stand-in. Scripts with Cmd+C, X or V touch the real clipboard.

`BLOCKS_TEST_PICK=file:file` answers the panels that ask for a picture or documents. `BLOCKS_TEST_SAVE=/tmp/out` answers the
panel to export, and keeps printing from opening the browser. `BLOCKS_RESOURCES` is the folder `resources` when the program
isn't in an app. A script that opens the preview shows a real window. Deleting a page puts its file in the real Trash,
unless `BLOCKS_TEST_TRASH` names another folder.

## Look, bar, search and help

- `theme.blood` has the colours, light and dark, and the typefaces, both from Substance. Colours come from the service `Paint`:
  never write one in a view. `tools/fonts.py` makes the files in `resources/fonts`.
- `front.blood` has what is around the page: search, find, the menu, export, print, and the undo of a deleted page.
  `frontview.blood` draws it, the bar and the help chat.
- `home.blood` is Home. The page stays open under it, and Home is drawn in the stack named `page`, so that focus that goes back to
  the page goes to Home. What is about the page leaves Home first: add such a message to `Msg.needs_page`.
- `web.blood` writes a page as the HTML that Substance gives readers, with its class names. Text goes through `html_text` and
  addresses through `web_address`, always. `blocks --to-html PAGE.json` shows it. When an article looks different in
  Substance, change `WEB_STYLE`.
- `preview.blood` is the window: the same program started as `blocks --preview FOLDER RESOURCES`, with a server behind a secret
  path. Pages go in as lines of JSON. With a fourth word there is no window, and the address goes to standard output.
- `help.blood` is the chat. `resources/help` has Substance's guide, copied by `tools/guide.sh PATH_TO_SUBSTANCE`, and
  `blocks.md` about this app: **when a feature changes, change `blocks.md` in the same pull request.** What was said is only
  added to (`past`), and answers go back as they came, or Claude refuses them. What it can do is
  in `hands.blood`: **when a person can do something new in the app, give the chat a tool for it.** Tools may only do what can
  be undone and stays on this Mac, or what the person does themself in the app without being asked, such as folders that also
  change in Substance. Sending and publishing keep their button. Files and addresses are only used when the person wrote them
  in the chat, since pages can hold words of somebody else. A tool that takes a while gives a `Wait`.
- `script.blood` writes a page as text for Claude and reads it back, for Cmd+J and for the chat. Every kind of block needs a
  form there and in `FORMS` (`guide.blood`), or Claude would lose it. `check.blood` finds what Substance would refuse or show
  as broken. 
- `resources/skills` has Blocks' own skills, which Claude always gets: five for writing, for Cmd+J and the chat, and `tasks.md` for
  the chat, which has tools. They started from Substance's `convex/designSkills.ts`, but R, data, widgets, references and
  dashboards work differently here. **When one of those changes, change the skill.** Their R examples have to run in Blocks.
- An R from a saved session can break when DuckDB and a package that isn't in the session are used together: "call_indirect",
  "Out of bounds memory access" or "Maximum call stack size exceeded", and after it nothing works. Why isn't known: memory, the
  table of functions and the linker's state come back exactly. `heal` in `rpage.blood` then starts a clean R, does again what was
  run before, and saves a session with the package.
- `design.blood` has the design of plots and diagrams. R draws in the light form of it, and `lookOf` in `tools/plots.mjs` marks
  the SVG with it, which is how the dark picture and Substance get their colours. It has Substance's three presets (`convex/docStyleConfig.ts` there).

## Voice

- The model is Rumble-2-Flash of Reson8, which only turns speech into text. It is never in the app or the repository:
  `voice.blood` downloads it at a fixed version, goes on where a download stopped, and uses a file only when its SHA-256 is the
  one written there. A new version of the model needs new sums, and a look at `vendor/qwen-asr/README.md`.
- `native/voice.c` is the helper, the same program started as `blocks --voice-engine FOLDER`. It records, finds speech and
  silence, and runs the model with the C code in `vendor/qwen-asr`. The lines it takes and gives are at its top. It ends when
  its input does. Nothing of the sound is written to disk or to a log.
- `voicedesk.blood` is what the person sees: `VoiceFor` says where words go. A spoken request to Claude is sent at once, but
  its text still waits for "Keep". Listening never starts by itself.
- Answers are read by `/usr/bin/say`, with the text on its standard input.
- Blood allows no `-ffast-math` in `c_flags`; the model is about 3% slower without it.
- A release with the hardened runtime needs the entitlement `com.apple.security.device.audio-input`, or macOS gives silence.
  A build signed with `-` is a new app to macOS each time, so it asks for the microphone again.

To test without a microphone, set `BLOCKS_TEST_SOUND=file.wav` (16 kHz, mono, 16 bits; `say -o` and `afconvert` make one),
`BLOCKS_VOICE_FOLDER` for the model, and `BLOCKS_TEST_SAY=file`, which takes what would be said.
`BLOCKS_TEST_VOICE_URL=http://127.0.0.1:PORT` is a server to download from.

## Updates

`update.blood` looks for a release, checks it and puts it in place. The worker `look_for` leaves a checked app in `update/`
beside the pages; `end_update` is the last thing before Blocks ends, and swaps the two apps by renaming them. It isn't done
earlier, because helpers are started from the app's own program and files are read from its resources while it runs.

- What may be installed is decided by `rule_of`: the designated requirement that macOS made from the certificate of the app
  that runs. An app signed with `-` has none and never updates, so builds of your own are left alone. **Another certificate or
  another `CFBundleIdentifier` cuts off everybody who has Blocks**: they have to download it by hand.
- What is new goes at the top of `resources/news.json`, in a few short points for the people who use Blocks. Home shows it, and the
  script puts it in `latest.json`, so that older versions can say what an update brings.
- The version is in `settings.blood`, `build.sh` and `package.blood`. `tools/release.sh` stops when they differ.
- `latest.json` has to stay readable for old versions: add fields, never change or remove one.
- `BLOCKS_TEST_UPDATE_URL=http://127.0.0.1:PORT/latest.json` replaces the server, and lets a script look for updates too.
  `tools/try-update.sh` plays all of it with a certificate made for the test: an update, and ones that have to be refused.

## Importing

`import/` (`blocks.importer`) reads documents, modelled on Firecrawl's anydoc (https://github.com/firecrawl/anydoc): one
reader for each format, all filling the same `Doc` of blocks and pictures. It opens no files and never goes on the web;
`intake.blood` does the files. `importer.format_of` looks at what is in a file, and at its name only to tell kinds of text
apart. Try a document without the window:

    blocks --to-markdown FILE [FOLDER FOR PICTURES]

Not read: .doc, .xls and .ppt from before 2007, .xlsb, scanned PDFs, PDFs with a password. The `pdf` package only finds
the objects in a PDF; `pdftext.blood` reads the text with its places, and `pdf.blood` makes lines, columns, paragraphs and
tables of it.

Figures: `figures.blood` finds what is drawn on a page (lines, and pictures with their labels), takes its words out of the text
and makes it a `Cut`, a part of a page. A page that macOS saved again is one form with
everything in it, which is no figure. Only macOS can draw a cut, so `intake.blood` starts `blocks --cut-pdf` for that, which
is `native/pdf.c`; on Linux a cut is a picture that can't be shown. `chart.blood` turns the lines, dots and bars of a chart into
numbers by what stands along its axes, and writes them as ggplot2 code under the picture. It answers nothing when it isn't
sure: a wrong number is worse than none. After a change there, try it on PDFs made by ggplot2, base R and matplotlib and on
some papers of arXiv, draw the code with R, and look at both side by side.

A table is one block: its text has `table.CELL` between cells and `table.ROW_END` between rows. Pictures are files in
`images` beside the pages, named after what is in them.

## Substance

Blocks sends pages to Substance (https://substance.page), whose code is in the GitHub repository bob-rietveld/substance.
It uses the addresses made for the R package substancer: `/r/target`, `/r/upload` and `/r/documents` on
https://api.substance.page (`convex/fromR.ts` there), after an OAuth sign-in in the browser with a code that comes back to a
port on this Mac. This is the old way, for a Substance without the addresses under "Keeping up with documents".

- `qmd.blood` writes a page as Quarto Markdown. Substance looks for `@`, `$`, backticks and braces before it looks at
  escapes, so those are written by number, such as `&#64;`. `blocks --to-quarto PAGE.json` shows what is sent. Check changes
  against `src/lib/quarto/parse.ts` in Substance.
- `substance.blood` is the worker: sign-in, renewing it, pictures and documents. Everything goes through /usr/bin/curl with
  its settings on standard input, so that no key is on a command line or goes over Blood's own TLS, which nobody audited.
- `desk.blood` is the panel's side of it, and `draw_desk` in `view.blood` draws it. The sign-in is one keychain item for each server.
- A page's file remembers its document in `sent`, with prints of what the document and the readers have.
- Publishing always asks first. The panel never publishes on a first press or on a double click.

`BLOCKS_SUBSTANCE_URL=http://127.0.0.1:PORT` replaces Substance with a local stand-in. Then the keychain is left alone and
curl plays the browser. Never test against a real account without asking its owner.

### Keeping up with documents

Blocks reads and changes the documents of Substance themselves, through `/blocks/documents`, `version`, `read`, `file`,
`save` and `publish` (`convex/fromBlocks.ts` in Substance). When those answer 404 without an `error`, Substance is too old
and pages go the old way.

- `node.blood` turns Substance's JSON of a block into `Block`s and back. What Blocks doesn't know is kept word for word
  (`Kind.Other`), and reading and writing a block gives the same JSON, or it would be sent as a change.
- `sync.blood` compares and merges, without a window: `changes_of` is what to send, `merged` brings in what came, `adopt`
  takes over what Substance made of a save. A `Base` is the document as Substance last gave it, kept in `substance/` beside
  the pages.
- `syncdesk.blood` decides when: `beat` runs about once a second, `flush` saves, `send_rest` saves before a page closes or
  the app quits. One chore goes at a time. `clean` is the last edit that is in Substance.
- A block changed on both sides gets `clash` 1 (ours), and 2 (theirs) right after it; 3 is ours where theirs was deleted.
  Blocks with a clash are never sent.
- Every block needs an `id`: `tidy` gives them out. Without one a save would add the block again.
- `light.blood` has the dot that says how a page stands. For the open page it follows `State.sync`; for the others it is in `Page.light`,
  worked out by `disk_light` from the files, and has to be looked at again (`look_light`) when a closed page's files change.
- Opening a page may never change it. Compare the stand-in's log: no `save` after a `read`.

- `shelf.blood` has the folders. `meet` brings Substance's list and ours together from what both last agreed on (`was_name`,
  `was_up`, `was`), `next_deed` is the next change to send, `did` and `undo` take in the answer. They are in `folders/` beside
  the pages, with which pages hide their R code; that choice isn't sent. The code of one block is hidden by `folded` in its attributes, as in
  Substance, and `opened` shows it for now. Hidden code is one thing for the editor, like a picture: nothing changes code that nobody sees. A list without `folders` is from an older Substance.
- `settings.blood` has the two servers. Merges to `main` in Substance go to the dev server, and later to the real one. Each
  has its own keychain item. Pages and folders of both are in one list: `Sent.server` and `Folder.home` say which one they
  belong to, and nothing goes to another server (`State.away`). `turn_over` switches by starting a new `State`. `join_dev`
  brings in the pages that 0.7.0 kept apart in `dev/`.

To test, answer the `/blocks` addresses from a small local server and set `BLOCKS_SUBSTANCE_URL`.

## The other blocks

- `things.blood` has what is neither text nor R: equations, diagrams, notes, tabs, columns, controls and references, and
  how each is numbered and laid out. `forms.blood` is the panel with their settings.
- `drawer.blood` draws equations and diagrams in a hidden web view, started as `blocks --draw-engine FOLDER`, with MathJax
  and mermaid. Both are fetched once at a fixed version, and used only when their SHA-256 is the one written there. The
  pictures are kept, so that a page shows at once the next time.
- Values of R in the text and of controls run by themselves only after an edit here. Code that came from Substance waits
  until the person runs it.

## R

R blocks are run by webR 0.6.1 (R 4.6), the version Substance uses.

- `engine.blood` is the helper, the same program started as `blocks --r-engine FOLDER`: a hidden WKWebView, and a server on
  this Mac behind a secret path that hands it webR and packages and keeps them in FOLDER. Jobs go in as lines of JSON, news
  comes out the same way. The page may only talk to that server, so R code can't go on the web.
- R starts in a second with its packages loaded, because it starts from a saved session: `session` in FOLDER holds the
  installed files of packages and R's memory after they were loaded. `rfast.blood` explains how, and goes in front of webR's
  worker. When a run or a page uses a package that the session lacks, `blocks --r-pack FOLDER PACKAGE...` saves a new one in
  the background, tries it, and puts it in place for the next start. A session only fits the same program, time zone and
  language; otherwise R loads packages the slow way and a new session is saved. `session.failed` says why saving went wrong.
- Plots are drawn by svglite as Substance does it. `rplots.blood` is **made from Substance's own code** by
  `node tools/plots.mjs PATH_TO_SUBSTANCE`: how R draws, and how a plot is recoloured. Run that when plots change
  there; never edit the file. A plot is `plot-HASH.svg` in the light form of the page's design with a mark that says so, and beside it are its
  pictures `plot-HASH.light.png` and `plot-HASH.dark.png`, since the app can't draw SVG. `plot_face` picks one. One that is
  missing, as for a plot from Substance, is made by the drawing helper (`State.wish_faces`). Web pages, the preview and
  Substance get the SVG. Larger than 1 MB, or without svglite (no internet at the first start), a plot is only a PNG.
- WebKit draws an SVG before the fonts inside it are there. `face` in `tools/plots.mjs` waits until it sees them.
- `State.warm_r` has R started, and packages loaded, as soon as a page with an R block is open.
- `rpage.blood` is the page in the web view. It finds the packages that code names, has them and all they need downloaded
  side by side, and runs the code. `rsetup.blood` is the R that makes tables of results, taken from Substance: keep the two alike.
- `r.blood` is the worker that starts the helper on the first run, and `rdesk.blood` what the buttons do. Stopping ends the
  helper: `webR.interrupt()` leaves R stuck for every later job.
- `output.blood` lays out what the code gave. A table is one line of JSON after the character 29, the way Substance has it.
- A block keeps its last result in `gave`, with the code that gave it. It counts as new only while that code is the same.
- macOS puts a web view that isn't on screen to sleep after some seconds, unless `inactiveSchedulingPolicy` is none.

### Data files

- `data.blood` is the list of a page's files without a window, tested in `data_tests.blood`. `meet` brings Substance's list and
  ours together, `next_deed` is the next change to send, `did` and `undo` take in the answer. A file is its SHA-256 (`sha`),
  and `have` is the copy that is on this Mac, which can be another one. Numbers from Substance (`id`) belong to one document.
- Lists are in `data/lists/` beside the pages and copies in `data/`, named after their SHA-256. A list that can't be read is
  left alone, never written over. `drop_old_data` clears copies that no page has used for 30 days.
- `datadesk.blood` has the panel's side and the worker, which copies with `cp -c` and fetches with curl. `dataview.blood` draws it.
- `sync.blood` sends changes to `/blocks/data` in Substance. A version or a document without `data` is from an older one.
- Uploading isn't there yet, but Blocks can already fetch: a file with `stored` true has a copy at Substance, whose address
  `/blocks/data` gives with `do: "file"`. What is missing is sending one, and a choice for it on each file.
- Only addresses the person added themselves are fetched without asking (`mine`). Private addresses never are.
- R gets the files of the page through the engine's server, read lazily (`rfast.blood`), so that a large file isn't loaded whole.
- `rsetup.blood` mends duckplyr 1.2.1, whose `switch()` with an empty last answer fails in webR. DuckDB doesn't survive in a
  saved session, so it is installed anew in each (`unsaved` in `rpage.blood`).

Delete `session` in that folder to measure a first start. When webR gets a new version, check `rfast.blood`: it uses
functions inside `R.js` (`loadDynamicLibrary`, `getMemory`, `addFunction`) that are nobody's promise.

`BLOCKS_R_FOLDER` moves the downloaded files, so that tests don't touch `~/Library/Application Support/Blocks/R`.
