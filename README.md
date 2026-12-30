<img src="docs/logo.png" width="128" alt="Blocks logo: a red drop made of three stacked blocks, with an orange sun in it">

# Blocks

A small Mac app for writing in blocks, with Claude built in. It is the companion app to [Substance](https://substance.page): write on your Mac, then publish the page as an article. It is written in [Blood](https://github.com/anomalyco/blood).

![A page in Blocks](docs/page.png)

## What it does

- **Blocks:** headings, lists, to-dos, quotes, code, tables and pictures. Type `/` to choose one, or use Markdown.
- **Claude:** press Cmd+J to ask for text or changes. You need your own Claude API key, which is kept in the Mac's keychain.
- **Import:** Word, Excel, PowerPoint, OpenDocument, RTF, EPUB, PDF, web pages, CSV and Markdown.
- **Substance:** save a page as a private document, or publish it as an article. Publishing always asks first.

Pages are saved on your Mac, in `~/Library/Application Support/Blocks`.

## Build it

You need a Mac with Apple silicon, macOS 15 or later, Apple's command line tools (`xcode-select --install`) and Blood 0.0.26.

```sh
./build.sh
open Blocks.app
```

The build is signed for local use only.

## Not there yet

- Running R.
- Bringing documents from Substance back into Blocks.

[AGENTS.md](AGENTS.md) explains how the code is laid out and tested. The logo is drawn in `docs/logo.svg`, and `icon.icns` is made from it.
