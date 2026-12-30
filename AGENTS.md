This is a Blood package (`package.blood` + `.blood` files).
Run `blood guide` for syntax/laws, `blood guide std` for typed stdlib signatures, and `blood guide list` for all topics.
Run `blood check` and `blood test` after edits (both auto-sync disk).

## Testing without a window

The built program plays a script when it is started like this, and saves a picture of the end:

    BLOCKS_FOLDER=/tmp/pages Blocks.app/Contents/MacOS/blocks --headless-render out.png --frames 9 'text /head' 'key enter' 'text Hello'

`play.blood` lists the lines a script can have. Always set `BLOCKS_FOLDER`, or the script edits the real pages in
`~/Library/Application Support/Blocks`. `BLOCKS_TEST_URL` and `BLOCKS_TEST_KEY` together replace the Claude service and the
key with a local stand-in. Scripts with Cmd+C, X or V touch the real clipboard.

`BLOCKS_TEST_PICK=file:file` answers the panels that ask for a picture or documents.

## Importing

`import/` (`blocks.importer`) reads documents, modelled on Firecrawl's anydoc (https://github.com/firecrawl/anydoc): one
reader for each format, all filling the same `Doc` of blocks and pictures. It opens no files and never goes on the web;
`intake.blood` does the files. `importer.format_of` looks at what is in a file, and at its name only to tell kinds of text
apart. Try a document without the window:

    blocks --to-markdown FILE [FOLDER FOR PICTURES]

Not read: .doc, .xls and .ppt from before 2007, .xlsb, scanned PDFs, PDFs with a password. The `pdf` package only finds
the objects in a PDF; `pdftext.blood` reads the text with its places, and `pdf.blood` makes lines, columns, paragraphs and
tables of it.

A table is one block: its text has `table.CELL` between cells and `table.ROW_END` between rows. Pictures are files in
`images` beside the pages, named after what is in them.

## Substance

Blocks sends pages to Substance (https://substance.page), whose code is in the GitHub repository bob-rietveld/substance.
It uses the addresses made for the R package substancer: `/r/target`, `/r/upload` and `/r/documents` on
https://api.substance.page (`convex/fromR.ts` there), after an OAuth sign-in in the browser with a code that comes back to a
port on this Mac. Nothing in Substance had to change.

- `qmd.blood` writes a page as Quarto Markdown. Substance looks for `@`, `$`, backticks and braces before it looks at
  escapes, so those are written by number, such as `&#64;`. `blocks --to-quarto PAGE.json` shows what is sent. Check changes
  against `src/lib/quarto/parse.ts` in Substance.
- `substance.blood` is the worker: sign-in, renewing it, pictures and documents. Everything goes through /usr/bin/curl with
  its settings on standard input, so that no key is on a command line or goes over Blood's own TLS, which nobody audited.
- `desk.blood` is the panel's side of it, and `draw_desk` in `view.blood` draws it. The sign-in is one keychain item.
- A page's file remembers its document in `sent`, with prints of what the document and the readers have.
- Publishing always asks first. The panel never publishes on a first press or on a double click.

`BLOCKS_SUBSTANCE_URL=http://127.0.0.1:PORT` replaces Substance with a local stand-in. Then the keychain is left alone and
curl plays the browser. Never test against a real account without asking its owner.

Not there yet: bringing documents from Substance back into Blocks.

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
- `State.warm_r` has R started, and packages loaded, as soon as a page with an R block is open.
- `rpage.blood` is the page in the web view. It finds the packages that code names, has them and all they need downloaded
  side by side, and runs the code. `rsetup.blood` is the R that makes tables of results, taken from Substance: keep the two alike.
- `r.blood` is the worker that starts the helper on the first run, and `rdesk.blood` what the buttons do. Stopping ends the
  helper: `webR.interrupt()` leaves R stuck for every later job.
- `output.blood` lays out what the code gave. A table is one line of JSON after the character 29, the way Substance has it.
- A block keeps its last result in `gave`, with the code that gave it. It counts as new only while that code is the same.
- macOS puts a web view that isn't on screen to sleep after some seconds, unless `inactiveSchedulingPolicy` is none.

Delete `session` in that folder to measure a first start. When webR gets a new version, check `rfast.blood`: it uses
functions inside `R.js` (`loadDynamicLibrary`, `getMemory`, `addFunction`) that are nobody's promise.

`BLOCKS_R_FOLDER` moves the downloaded files, so that tests don't touch `~/Library/Caches/local.blood.blocks`.
