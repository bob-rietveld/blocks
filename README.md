<img src="docs/logo.png" width="128" alt="Blocks logo: a red drop made of three stacked blocks, with an orange sun in it">

# Blocks

A small Mac app for writing in blocks, with Claude built in. It is the companion app to [Substance](https://substance.page): write on your Mac, then publish the page as an article. It is written in [Blood](https://github.com/anomalyco/blood).

![A page in Blocks](docs/page.png)
![Home in Blocks](docs/home.png)

## What it does

- **Blocks:** headings, lists, to-dos, quotes, code, tables and pictures. Type `/` to choose one, or use Markdown.
- **R:** type `/r` or ```` ```{r} ```` for a block of R code, and press Cmd+Enter to run it. Tables, plots and text show under the code. The arrow on a block hides its code and keeps the results, in Substance too, and "Hide R code" under the three dots does that for the whole page, only on this Mac. `library(tidyverse)` and other packages load by themselves.
- **Data files:** "Data" at the top right has the CSV, TSV and Parquet files that the R code on the page reads. They work without internet.
- **Claude:** press Cmd+J to ask for text or changes. You need your own Claude API key, which is kept in the Mac's keychain.
- **Preview:** a window with the page as readers get it, which follows what you type. Nothing leaves your Mac.
- **Help:** a chat that knows Substance's own guide and this app, and can do nearly everything in the app for you. It uses the same Claude key.
- **Voice:** dictate on the page with Cmd+Shift+D, and ask Claude and the help chat out loud. It is off until you turn it on, and then downloads a speech model that runs on your Mac.
- **Search:** Cmd+P finds pages by their title and by what is on them, and everything the app can do. Cmd+F finds words on the page.
- **Home:** click the logo, or press Cmd+Shift+H, for the pages that were changed last and what is new in Blocks.
- **Export:** Markdown, a web page in one file, or print and PDF.
- **Import:** Word, Excel, PowerPoint, OpenDocument, RTF, EPUB, PDF (with its figures, and R code for its charts), web pages, CSV and Markdown.
- **Folders:** put pages in folders, and folders in folders. They stay the same as the folders in Substance.
- **More blocks:** equations, diagrams, notes, tabs, columns, sliders and other controls, references, footnotes and dashboards, the way Substance has them.
- **Substance:** open your documents, change them on your Mac, and publish them as articles. Publishing always asks first.

Settings, at the bottom left, has the Claude key, the connection with Substance, light or dark, the design of plots and diagrams, and which server is used. The buttons at the top right are about the page that is open.

Pages are saved on your Mac, in `~/Library/Application Support/Blocks`.

## Substance

Choose "Open from Substance" in the sidebar for a list of your documents. A page of your own becomes a private document when you send it from the Substance panel. From then on the page and the document stay the same:

- Blocks saves to Substance by itself, about three seconds after you stop typing. It sends only the blocks you changed.
- Every 30 seconds it asks whether the open document changed in Substance, and brings the changes in. You don't see each other type.
- Without internet you can keep writing. The changes go when there is a connection again and the page is open.
- When the same block changed in both places, you see both and choose: keep yours, use the other one, or keep both. Nothing is overwritten in silence.
- Shiny apps show as a card that opens them in Substance. They stay as they are when you save.

**Folders** go both ways too. Blocks looks for changes when it starts and every two minutes after that, and sends yours at once. Deleting a folder keeps what is in it, and needs "delete" to be allowed for agents in Substance's settings. A book shows as a folder, and can only be deleted in Substance. With a Substance that can't tell its folders yet, they stay on this Mac.

**The dev server.** Under Settings you can choose Substance's dev server, where new things are tried first. It has its own sign-in and documents, and "Dev server" shows beside the name of the app while you use it. All your pages and folders stay in the sidebar whichever server you use. A page is only sent to the server its document is on; with the other one in use it has a cloud with a line through it, and what you write waits on this Mac.

This needs a Substance that has the addresses for it ([bob-rietveld/substance#252](https://github.com/bob-rietveld/substance/pull/252)). With an older one, Blocks still sends pages and publishes them, but can't open documents.

## R

![An R block with a plot under it](docs/r.png)

R doesn't have to be installed. Blocks runs [webR](https://docs.r-wasm.org/webr/latest/), which is R made for web pages, in a hidden web view. Substance does the same.

- The first run downloads R, and `library()` downloads the packages it needs. For the tidyverse that is about 100 MB in all. They are kept with the pages, in `~/Library/Application Support/Blocks/R`, where a clean-up of the Mac leaves them alone, so later runs work without internet. Once R has run, it starts with Blocks, so the first block doesn't wait for it.
- After that, tidyverse is there at once. Blocks saves R with your packages already loaded, about 240 MB, and starts from that. It gets R ready as soon as you open a page with an R block.
- Cmd+Enter runs the block you are in, and Cmd+Shift+Enter runs them all from the top. Blocks on a page share their variables.
- Plots are SVG in the design of the page: its fonts and colours, light and dark. A colour you choose in the code stays. In Substance they follow the design of the document, without running again. A plot larger than 1 MB, such as one with tens of thousands of points, is a picture instead.
- Stop ends R, so its variables are gone and the page has to run again from the top.
- R can't go on the web, and of the files on your Mac it can only read the data files you gave the page. Interactive charts and maps don't show.
- A page goes to Substance with its R code and the results. Results of code that you changed since are left out.

### The design

Plots and diagrams follow the design of the document in Substance: its colours, letters, grid lines and size of text. Pages that are only on your Mac follow your publication, or what you choose in Settings under "Plots and diagrams…". Claude knows the design too. This needs a Substance with [bob-rietveld/substance#261](https://github.com/bob-rietveld/substance/pull/261); with an older one you get the choice in Settings, or Substance's own default.

### Data files

![The data files of a page](docs/data.png)

Press "Data" at the top right to add files, or to fetch one from a web address. R reads them with `dataset("sales")`, the way Substance does, or by the name of the file, as in `read_csv("sales.csv")` or `read_csv(here("data", "sales.csv"))`.

- Blocks keeps its own copy of each file, in `data` beside the pages. Your file stays where it is, and changing it changes nothing until you press "Replace…".
- A page that is also in Substance has the same list there. Adding, renaming, replacing or removing a file in one shows in the other.
- The files themselves aren't uploaded. A file that was added in Substance shows as "Not on this Mac" until you choose your copy once. Blocks checks that it is the same file, and says so when it isn't.
- A file you added from a web address comes by itself. For somebody else's, press "Fetch it" first, since the website sees who asks.
- A file can be 2 GB, and a page can have 30. Large CSV files take a while: 40 MB is about ten seconds each time R reads all of it.

This needs a Substance that has the addresses for it ([bob-rietveld/substance#254](https://github.com/bob-rietveld/substance/pull/254)). With an older one the list stays on this Mac.

## Preview

![The preview of a page](docs/preview.png)

"Preview" at the top right, or Cmd+Shift+P, shows the page the way Substance shows an article, with the same type, tables and tabs. It changes as you type. The name and colours of your publication aren't in it, and sliders don't move there.

## Voice

![Turning on speaking](docs/voice.png)

Choose "Speaking to Blocks…" in Settings. Blocks then downloads Rumble-2-Flash, the open speech model of [Reson8](https://huggingface.co/Reson8/Rumble-2-Flash) (1 GB, Apache 2.0). It isn't part of the app, and the same panel deletes it again.

- Cmd+Shift+D, or the microphone at the top, starts and stops dictating. The words come at the caret after each pause, with capitals and punctuation.
- In the panel of Cmd+J and in the help chat, press the microphone and talk. Blocks sends the question when you stop talking. What Claude writes on the page still waits for "Keep".
- The help chat reads its answer aloud when you asked out loud, with a voice of macOS. You can turn that off.
- It knows 45 languages and hears by itself which one you speak. The model only listens: it writes down what you say.
- Your voice stays on this Mac and isn't kept. Only the text of a question goes to Claude.
- It takes about 1 GB of memory, which is free again ten minutes after you last spoke. It was tried on a Mac with an M4.

## Help

![The help chat](docs/help.png)

The question mark at the top right, or Cmd+/, opens a chat that answers questions about Blocks and Substance. It reads the guide that Substance's own help chat has, which comes with the app. Ask it to do something and it does it: change the open page, make pages and sort them in folders, import documents, add data files and pictures, run R code and look at the plots, choose the design, export and print.

- What it writes is checked before it lands. A citation, label or data file that doesn't exist goes back to Claude, which also sees the errors of R and mends its code.
- Cmd+Z takes back a change on a page. A page it deletes goes to the Trash.
- It only opens files that you name in your question or choose in a window.
- It never sends or publishes: you press that button.

Help and Cmd+J have skills of their own, in [resources/skills](resources/skills): how to write R that runs here, charts, tables, articles and dashboards, and for Help how to do whole jobs. They started from the skills of Substance, and say what works differently in the app.

Questions go to Claude with your own key, together with the title of the open page, the names and columns of its data files, its references and its design. The text of a page goes along when the question needs it.

## Updates

Blocks looks for a new version when it starts and every six hours after that. It downloads it in the background, checks it, and puts it in place when you quit. "Restart to update" at the bottom left does that at once. Your pages aren't touched.

- Under Settings you can turn "Update by itself" off, and check whenever you like. Blocks then only updates when you press "Restart to update".
- Looking asks GitHub for one small file. Nothing about you or your pages goes along.
- Blocks has to be in a place it may change, such as Applications. Otherwise it says that there is a new version, and opens the page to download it.
- A copy you built yourself without a certificate doesn't update.

## Build it

You need a Mac with Apple silicon, macOS 15 or later, Apple's command line tools (`xcode-select --install`) and Blood 0.0.26.

```sh
./build.sh
open Blocks.app
```

Run `tools/certificate.sh` once to make a certificate in your keychain that the build is signed with. Without it, macOS asks for your password again after every build, before Blocks can read your Claude key.

### Releases

`tools/release.sh` makes `Blocks-VERSION.zip`, about 4 MB, and `latest.json`, which tells the Blocks of other people that there is a new version. Both go in a release of [bob-rietveld/blocks-releases](https://github.com/bob-rietveld/blocks-releases), a public repository without the code, since this one is private; the script prints the command. First put what is new at the top of `resources/news.json`: Home shows it, and so does an older Blocks that waits to update. The release has to be the latest one there, and not a draft or a pre-release.

Blocks only updates to a version that is signed with the same certificate as itself. So every release has to be signed with that certificate, and the script stops when there is none. Without it, or with another one, people have to download the new version by hand, once.

The build is signed for local use only. To give it to other people without a warning from macOS, it has to be signed and notarized with an Apple developer account.

## Not there yet

- Interactive charts.
- Uploading data files to Substance, and data files that are only on a document's cloud computer.
- Running Shiny apps.

[AGENTS.md](AGENTS.md) explains how the code is laid out and tested. The logo is drawn in `docs/logo.svg`, and `icon.icns` is made from it.
