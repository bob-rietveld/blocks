<img src="docs/logo.png" width="128" alt="Blocks logo: a red drop made of three stacked blocks, with an orange sun in it">

# Blocks

A small Mac app for writing in blocks, with Claude built in. It is the companion app to [Substance](https://substance.page): write on your Mac, then publish the page as an article. It is written in [Blood](https://github.com/anomalyco/blood).

![A page in Blocks](docs/page.png)

## What it does

- **Blocks:** headings, lists, to-dos, quotes, code, tables and pictures. Type `/` to choose one, or use Markdown.
- **R:** type `/r` or ```` ```{r} ```` for a block of R code, and press Cmd+Enter to run it. Tables, plots and text show under the code. `library(tidyverse)` and other packages load by themselves.
- **Claude:** press Cmd+J to ask for text or changes. You need your own Claude API key, which is kept in the Mac's keychain.
- **Import:** Word, Excel, PowerPoint, OpenDocument, RTF, EPUB, PDF, web pages, CSV and Markdown.
- **Substance:** save a page as a private document, or publish it as an article. Publishing always asks first.

Pages are saved on your Mac, in `~/Library/Application Support/Blocks`.

## R

![An R block with a plot under it](docs/r.png)

R doesn't have to be installed. Blocks runs [webR](https://docs.r-wasm.org/webr/latest/), which is R made for web pages, in a hidden web view. Substance does the same.

- The first run downloads R, and `library()` downloads the packages it needs. For the tidyverse that is about 100 MB in all. They are kept in `~/Library/Caches/local.blood.blocks`, so later runs work without internet.
- After that, tidyverse is there at once. Blocks saves R with your packages already loaded, about 240 MB, and starts from that. It gets R ready as soon as you open a page with an R block.
- Cmd+Enter runs the block you are in, and Cmd+Shift+Enter runs them all from the top. Blocks on a page share their variables.
- Stop ends R, so its variables are gone and the page has to run again from the top.
- R can't go on the web or read files on your Mac, and interactive charts and maps don't show.
- A page goes to Substance with its R code and the results. Results of code that you changed since are left out.

## Build it

You need a Mac with Apple silicon, macOS 15 or later, Apple's command line tools (`xcode-select --install`) and Blood 0.0.26.

```sh
./build.sh
open Blocks.app
```

The build is signed for local use only.

## Not there yet

- Files with data for R, and interactive charts.
- Bringing documents from Substance back into Blocks.

[AGENTS.md](AGENTS.md) explains how the code is laid out and tested. The logo is drawn in `docs/logo.svg`, and `icon.icns` is made from it.
