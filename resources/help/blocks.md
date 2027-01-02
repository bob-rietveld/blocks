# Blocks, the Mac app

Blocks is the companion of Substance on the Mac: write in blocks, run R, and publish the page as an article. It works without an account and without internet. The pages are on this Mac, in `~/Library/Application Support/Blocks`.

## Home

- Click the logo or **Home** at the top of the side bar, or press Cmd+Shift+H. The page that was open stays open under it. Blocks itself opens on the newest page.
- At the top are buttons to start with: **New page**, **Import a document**, **Open from Substance**, **Search** and **Ask for help**.
- **Latest pages** are the five that were changed last, with how each stands with Substance (the dots under "With Substance") and when it was changed. Click one to open it, or use the arrow keys and Return.
- **New in Blocks** says what the version in use brought. Click an older version to read about it in the browser. When an update is waiting, what it brings is above that, with **Restart to update**.

## Writing

- **New page** in the side bar, or Cmd+N. The first line is the title.
- Type `/` for a list of blocks: text, headings, lists, to-dos, quotes, code, R code, tables, pictures, equations, diagrams, notes, tabs, columns, sliders and other controls, footnotes, references, buttons and dividers. Markdown works too: `# ` for a heading, `- ` for a list, `[] ` for a to-do, `> ` for a quote, three backticks for code, `---` for a line.
- Select text for the bar with **Ask Claude**, bold, italic, strikethrough, code and links. Cmd+B, Cmd+I, Cmd+E for code, Cmd+Shift+S to strike through.
- Point at a block for the plus, which adds one, and the dots, which drag it or open its menu.
- Tab puts a list item under the one above it, and Shift+Tab takes it out.
- Cmd+Z undoes and Cmd+Shift+Z does it again. Cmd+D copies the block below itself.
- Everything saves by itself.

## Finding

- **Search** in the side bar, or Cmd+P: pages by their title and by the words on them, and everything the app can do.
- Cmd+F finds words on the open page. Return goes to the next one and Shift+Return to the one before. It can't replace.

## The buttons at the top right

- **Data**: the CSV, TSV and Parquet files that the R code on this page reads, 2 GB each and 30 at most. Read them with `dataset("name")` or `read_csv("name.csv")`. The files themselves aren't uploaded to Substance: only the list goes.
- **Preview**, or Cmd+Shift+P: a window with the page as readers get it once it is published. It follows what you type. Nothing is sent anywhere. Controls such as sliders show their value but don't move there, equations and diagrams show once Blocks has drawn them, and the name and colours of your publication aren't in it.
- **Publish**: connect to Substance, send the page there as a private document, and publish it. It always asks before readers can see something.
- The three dots: find in page, copy as Markdown, export as Markdown or as a web page, print or save as PDF, show or hide the code of all R blocks, keyboard shortcuts, move the page to a folder, and delete it.
- The question mark, or Cmd+/: this chat.

## Pages and folders

- The button with a folder beside **Pages** in the side bar makes a new folder. Point at a page or a folder there and press its dots to move, rename or delete it. Folders are the same as those in Substance.
- A deleted page goes to the Mac's Trash. **Undo** at the bottom of the window puts it back during the first ten seconds. The document in Substance stays.
- **Import**, or Cmd+O: Word, Excel, PowerPoint, OpenDocument, RTF, EPUB, PDF, web pages, CSV and Markdown.
- The figures of a PDF come over as pictures, drawn ones too. Under a chart that was drawn with lines, such as one from R or Python, is R code with its numbers, which draws it again with ggplot2. The numbers are read from the drawing. Look at both side by side before you use them: names of colors and lines can be missing. Import the original PDF: one that Preview or another program saved again can have its words drawn as shapes, and then there is no code. There is also none for maps of colors, box plots, diagrams and charts that are a photo or a scan. For those, ask this chat to redraw the picture in R: it estimates the numbers by eye.
- Export: Markdown, a web page in one file, or PDF by way of the browser's print window. There is no export to Word.

## R

- Type `/r`, write code, and press Cmd+Return to run the block. Cmd+Shift+Return runs all of them from the top.
- The arrow at the left of an R block hides its code and keeps what it gave. One line stays, with the start of the code and how many lines are hidden: click it to see the code again. The handle beside the block has **Hide code** and **Show code** too. The choice goes to Substance with the document, and one made there shows here.
- **Hide R code** under the three dots hides the code of all R blocks on that page, on this Mac only. A block that you open then stays open until you hide it or leave the page.
- Typing with the caret on a block whose code is hidden starts a new line under it. Backspace there shows the code first.
- R doesn't have to be installed. The first run downloads it, and packages come when `library()` asks for them; with the tidyverse that is about 100 MB. After that it works without internet.
- Plots take the fonts and colours of the page, in light and in dark. A colour chosen in the code stays, and `doc_colors()` gives the page's own. In Substance the same plot follows the document's design. A very large plot, over 1 MB, is a picture that keeps its colours.
- R can't go on the web, and reads only the data files of the page. Interactive charts, maps and Shiny apps don't run in Blocks; they do in Substance.

## The design of plots and diagrams

- A document of Substance has the design that was chosen there, under Settings or in its own design panel. Plots and diagrams in Blocks follow it: colours, letters, grid lines and the size of the text.
- Pages that are only on this Mac follow the design of the person's publication, or what they choose in Blocks: **Settings**, "Plots and diagrams…".
- Diagrams follow at once, and plots when their code runs again. In code, leave themes, fonts and colours out.

## Claude

- Cmd+J asks Claude to write or change text on the page. You see the answer first, and choose whether to keep it. R code that you keep runs at once.
- It knows the page, the names and columns of its data files, its references and labels, its design, and what the person told the AI in the settings of Substance. It can write everything a page can have: R code, captions, references, citations, equations, diagrams, notes, tabs, columns and controls. What it writes is checked first; when a label, citation or data file doesn't exist, Claude mends it by itself.
- With the caret in R code that gave an error, Cmd+J offers **Fix this code**.
- This chat can do what a person can do in the app: read and change the open page, make, move and delete pages and folders, import documents, add data files and pictures, run R code and look at the plots, choose the design, open documents of Substance, export and print. Cmd+Z takes back what it changed on a page. It can't send or publish: the person presses that button.
- To let this chat use a file, write its path in the question, or say "import a document" or "add a data file" and choose it in the window. It opens no other files.
- Claude and this chat need the person's own Claude API key: **Settings**, "Claude API key…". It is kept in the Mac's keychain. Anthropic bills its use to that key.

## Speaking

- **Settings**, "Speaking to Blocks…" turns it on. It is off at first, and needs a speech model of 1 GB, which the same panel downloads and can delete: Rumble-2-Flash, the open model of Reson8.
- Cmd+Shift+D, `/dictate` or the microphone at the top starts dictating on the page, and stops it. Words come at the caret after each pause. Escape stops too.
- In the panel of Cmd+J and in this chat, the microphone takes a question and sends it when the person stops talking. An answer here to a spoken question is read aloud; the panel can turn that off.
- It hears by itself which of 45 languages is spoken. There are no spoken commands such as "new line".
- The voice stays on this Mac and isn't kept. Only the text of a question goes to Claude.
- When nothing is heard, macOS may not allow it: System Settings, Privacy & Security, Microphone.

## With Substance

- **Open from Substance** in the side bar lists the documents of the account. The page and the document stay the same from then on: changes go about three seconds after typing stops, and changes from elsewhere come in every 30 seconds while the page is open.
- A dot beside each page in the side bar, on Home and at the top of the page says how it stands. Point at a page in the side bar and press the three dots that take its place: the menu says it in words.
  - An open grey ring: only on this Mac, or its document is on the other server.
  - Green: synced, the same as the document in Substance. With a ring around it: published too. Readers see new changes only after **Update the article**.
  - Orange: changes that aren't in Substance yet. A page that isn't open sends them when it is opened again.
  - Grey: not connected to Substance, or no internet. Nothing waits to be sent.
  - Red: a block was changed in both places and waits for a choice, or syncing didn't work. Open the page to see which.
- When a block changed in both places, both are shown to choose from.
- Without internet the changes wait on this Mac.
- Settings of an article such as its address, a password, sending it by email, comments, analytics, books, the look of the publication: those are in Substance itself, in the browser.

## Settings

At the bottom left, or Cmd+,: the Claude key, speaking, the connection with Substance, light or dark, the design of plots and diagrams, which server is used, and updates. The dev server is for trying new things.

## Updates

- Blocks looks for a new version when it starts and every six hours, downloads it, and puts it in place when the person quits. **Restart to update** at the bottom left, on **Home**, or in **Settings**, does that at once. Pages stay as they are.
- **Settings**, "Update by itself" turns that off. "Check for updates" there looks now, and then "Restart to update" puts it in place.
- "New version" at the bottom left means that Blocks can't change itself where it is. Move it to Applications, or press it to download the new version.
- "Built on this Mac" in the settings means a copy without a certificate, which doesn't update.
