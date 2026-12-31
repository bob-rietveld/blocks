# Writing

## The editor

- A new document starts in its title. Press Enter to go on to the text, and click the title to change it later.
- Type `/` for everything you can add: headings, lists, quotes, tables, equations, **R code**, **R value**, **Control**, **Shiny app**, **Dashboard**, **Image**, **Diagram**, **Video**, **Footnote**, **Citation**, **Two columns** and **Ask AI**. Type on to search the list, such as `/table` or `/plot`. **Code to read** is code in any language, which doesn't run.
- To write on below the last block, click the empty page under it, or press the down arrow on its last line.
- Select text for a toolbar with bold, italic, colours, links, alignment and the AI button.
- Point at a block to get its handle at the left. Drag it to move the block, or click it to delete or colour the block. The plus beside it adds a block.
- Point at a table for handles that add or delete rows and columns.
- Everything is saved as you type. There is no save button.
- Without a connection, a line above the text says so. Keep the page open and go on writing: it is saved when the connection is back, and the line says that too. If you close the page before that, you lose what you wrote offline.
- Undo with Ctrl+Z (Cmd+Z on a Mac), and redo with Ctrl+Shift+Z (Cmd+Shift+Z). To go further back, use **History**.
- A document holds about 900 KB of text and printed output. Plots don't count.

What isn't possible: there are no merged table cells, page numbers or a printed table of contents. For a table of contents, make a book.

## Shortcuts

| To do this | Type or press (Cmd instead of Ctrl on a Mac) |
| --- | --- |
| Bold, italic, underline | Ctrl+B, Ctrl+I, Ctrl+U |
| Make a link of selected text | Ctrl+K |
| Heading 1, 2 or 3 | `#`, `##` or `###` and a space at the start of a line |
| Bullet list, numbered list, check list | `-`, `1.` or `[]` and a space |
| Quote | `>` and a space |
| Nest a list item, and back | Tab, Shift+Tab |
| Equation in a sentence | `$x^2$` |
| Equation on its own line | `$$` and a space on an empty line |
| R result in a sentence | `` `r mean(x)` `` |
| Footnote | `^[The note.]` |
| Refer to a figure, or cite a work | `@`, then choose from the list |
| Cite a work by its key | `[@smith2020, p. 3]` |
| Run an R block | Shift+Enter or Ctrl+Enter |
| Ask the AI about an R block | Ctrl+J |
| The menu for everything | Ctrl+K, with nothing selected |

## Images

- Paste an image or a screenshot into the text, or drop a file on it. Or type `/image` and choose **Upload**, or **Web address** for one that is on the web already.
- An image can be PNG, JPEG, GIF or WebP, up to 10 MB. Save another kind, such as SVG or HEIC, as PNG or JPEG first. Some mail programs don't show WebP, so use PNG or JPEG in a newsletter.
- Click an image for its toolbar: a caption, another image in its place, download, alignment or delete. Drag its sides to change its width.
- Readers see it in the article, the view link, the PDF and the email. An uploaded image is deleted with its document, unless another document has it too.
- A video needs a web address: Substance doesn't keep video files.

## Layout: columns, tabs, notes, buttons, a picture beside text

Type `/` and look under **Layout** for parts that make a document read like a web page. Readers see them in the article or page; an email and the PDF show them plainly.

- **Two columns** and **Three columns**: text, charts, pictures and anything else beside each other. Write in each one as you do elsewhere, with `/` too. Drag a block by its handle to the side of another one to make columns of them, or into a column that is there. Point between two columns and drag the line to make one wider. A column that you empty goes away. On a phone the columns come under each other, and in an email too. There are no columns within columns.
- **Speaker notes**: what you want to say at a slide. Nobody who reads the published document gets them. See Slides.
- **Tabs**: parts that readers switch between, such as a chart, its table and how it was made. `/tabs` starts with two. Type the name of a tab and press Enter: what is indented under the name is in the tab, and anything can go in it. **Add a tab** makes one more after it. While you write, all tabs stand below each other; readers see one at a time, the first one first. **The first of other tabs** starts another set right below. In an email, the PDF, an e-book and a Word file they are below each other, each under its name.
- **Note**: words that stand apart, in a box, also known as a callout. Choose **Plain**, **Tip**, **Important**, **Caution** or **Warning** under it, and give it a **Title** if you like. With **Open, readers can close it** or **Closed, readers can open it** it folds; an email and the PDF show all of it.
- **Button**: a link that looks like a button. Type its words, and give its address under **Leads to**: one that starts with https://, or / and the name of a page of your own site, such as /pricing. **Filled** or **Outline** is how it looks. Buttons after each other stand side by side.
- **Picture beside text**: a picture with text next to it. Upload the picture or give its address, say what it shows, and write the text in the lines under it, which are indented. Choose **Picture on the right** or **Picture on the left**. On a phone the picture and the text come under each other.
- **Page in a frame**: another page, shown inside yours, such as one of your hosted pages or dashboards. Give its address under **Page**, and how high it is. The page is kept apart from yours: it can't read anything of your site. Some websites refuse to be shown in a frame. In an email and the PDF it is a link.
- **Opening**: how the published page starts. Its words stand large under the title, its picture beside them, and buttons that come first in it go there too. **Soft colour**, **The site's colour** or **Dark** puts a band of colour behind the title. A document has one opening; a second one is shown as plain text.
- To fold text open and closed, use a toggle list (`/toggle`), and for steps a numbered list.
- In a file of Markdown or Quarto these parts are blocks between three backticks named note, tab, button, beside, frame, opening and speaker. In a Quarto file columns, tabs (`.panel-tabset`), notes (`.callout-tip` and the like) and speaker notes are the ones of Quarto, both ways.
- You can't write HTML or CSS.

## How much you see

The bar above the document stays while you scroll. The button for the side pane and where R runs are on the left. On the right are **Publish**, for the owner of the document, and the button for focus mode. On a very small phone **Publish** is only in the side pane. **Update** and the reading view join it once the document has R in it.

**Focus mode** takes all menus away and leaves the title and the text. Press the last button above the document (four corners), or Alt+Shift+F (Option+Shift+F on a Mac), or choose **Focus mode** in the Cmd+K menu. On a phone it is in the menu of the reading view. Press Esc to bring the menus back, or move the mouse and press **Show menus** at the top right; on a touch screen that button stays. Typing `/` and selecting text still work, and so does everything that was running.

**All**, **Output** and **Text**, above the document, choose how much you see of the R blocks. **All** shows everything but what the writer folded, **Output** hides the code, and **Text** leaves only text, plots and tables. This is only for you and changes nothing for others. On a phone, or beside a wide pane, they are a menu.

The small arrow at the left of an R block folds its code. When you may edit and see **All**, that is saved for everyone.

## Equations and diagrams

- Equations are written in LaTeX. Type `/equation`, or **Equation in text** for one inside a sentence. Press Enter when it is done, and click it to change it.
- **Diagram** (`/diagram`) draws a flowchart, sequence, timeline or other diagram from a few lines of text, in the language Mermaid. It starts with an example and redraws as you type. You can also ask the **Chat** tab to draw one.

## Footnotes, figure numbers and references

Everything here gets its number by itself. Add or move something, and every number and every "Figure 2" in the text follows, also for readers, in the PDF, in a book and in emails.

- **Footnote**: type `/footnote`, or `^[The note.]` in the text. Click its number to change the words. Readers find the notes at the end of the article, and a click on a number goes there and back. In a PDF they are at the bottom of the page.
- **Caption** (`/caption`) gives the image, plot or table next to the cursor a number, such as Figure 1. Type what it shows after the number. A caption for a table counts tables. Click the number to change a figure into a table, or back.
- To refer to a figure, type `@` in the text and choose it from the list. The text then says Figure 2, and a click goes there. **Reference to a figure** in the `/` menu does the same. A figure, table or equation without a number is in the list too, and gets one when you choose it.
- **Citation**: type `@` and choose **Cite a new work**. Give a DOI, a link to the paper, its title or BibTeX, and press **Add**. With a title you choose from what is found. The text then says (Smith 2020), and the work is in the document's list. The next time, `@` and the name of the author finds it there.
- Click a citation to change it. `[@smith2020, p. 3]` adds a page, `[see @smith2020; @jones2019]` has two works, `[-@smith2020]` gives only the year, and `@smith2020` without brackets reads as Smith (2020).
- **References** is the list of the works, in the order of their names. It is added at the end with your first citation, and you can drag it elsewhere. Readers see only the works that are cited, unless you tick **Show readers works that aren't cited**. **Remove** takes out a work that nothing cites.
- From Zotero, EndNote or Mendeley, export your works as BibTeX and press **Upload a .bib file** in the list. To correct a name or a year, press **Edit as BibTeX**.
- A citation or a reference with a question mark has lost what it points to: the work isn't in the list, or the caption is gone.
- The look is Chicago author-date, the standard of Quarto. Other styles, such as APA or numbers between brackets, aren't possible. One document holds up to 200,000 characters of BibTeX.
- In a book, each chapter has its own numbers, notes and references. A document can't refer to a figure in another one.
- Zotero and EndNote aren't connected: when something changes there, upload the file again. DOIs are looked up at doi.org and titles at Crossref, which get only what you typed.

## Controls: sliders, choices and switches

- Type `/slider`, and press **Edit** on the control to set it up, then **Done**.
- There are three kinds. A **Slider** has a lowest and a highest value and a step. A **Choice** has options, separated by commas. A **Switch** is `TRUE` or `FALSE`.
- **R variable** is the name to use in your R code: a control named `n` with the value 50 works like `n <- 50`. **Label** is what readers see. Two controls can't have the same name: the settings say so, and the control keeps the name it had until you choose a free one.
- Moving it runs the R blocks and R values that use the variable.
- If a control changes nothing, it says why: no code uses the name, the name is in quotes, a block sets the variable itself, or a column in the data has the same name. Press **Connect with AI** to have the code changed so that it uses the control.
- Readers of a published article can move controls too: see Interactive articles, in Publishing. On a view link, and for people who can only view, a control stays as it is.

## The side pane

The first button above the document, at the left of where R runs, opens the pane on the left. It has six tabs:

- **Chat**: ask about the document, or have it changed. See AI and voice.
- **Analysis**: the R blocks, data files and the graph.
- **History**: earlier versions.
- **Publication**: how the document goes out to readers. On top is how it stands with them, with the button to publish. Below it are **Publish as**, **Title and cover**, **What readers can do**, **When**, **Email** (once an article is published) and **Social media**. Some lines show only where they are set up.
- **Collaboration**: who can open the document itself, with **Work on it together**, **Comments** and **Let people read it**.
- **File**: the document as a file, with **Design**, **Export** and **GitHub**, where that is set up.

Analysis, Publication, Collaboration and File open as a short list, where each line shows where it stands, such as **Off** or **Not linked**. Choose a line to open it, and use the link at the top to go back. When the pane is too narrow for all the tabs, scroll them sideways, or drag its edge to make it wider. Close it with the cross, or with Esc when the cursor isn't in the text.

## Design

A document follows the [document style](/settings#design/documents) of its owner, or has a design of its own. For one of its own, open **File**, then **Design**, and choose **Its own**. Anyone who can edit the document can do that.

- Pick a **Theme** (Paper, Clay or Graphite) and a **Colour**: the theme's, or one of your own. **More options** has the font of chart text, gridlines and text size.
- The colour is used everywhere in the document: charts start with it, diagrams take it, and it underlines links and marks quotes, R values and controls. The text itself keeps its own colour. A very pale colour is drawn a little darker so that it shows.
- Everyone who reads the document sees the design, also in the article, the view link and PDF. A Quarto file has it when you ask for it in **Export**.
- The page, diagrams and plots change at once, also in a published article, a book and a view link: a plot takes the new colours without its R block running again. Emails, PDFs and exported files get the colours the design has when you make them.
- Changing the font of chart text, the gridlines or the text size moves things in a plot, so those plots are marked **Outdated**: press **Update** to draw them again. The same goes for the still picture behind an interactive plot.
- A plot that was drawn before plots could do this keeps its look until its block runs again: use **Run everything** once. So does a very large plot, which is stored as a picture, and a colour that your own code chose always stays.
- **My style** goes back to your document style. In a document of someone else it is called **Owner’s style**, and it is theirs.
- If you have a publication, its [site theme](/settings#design/theme) sets the page and text colour of your charts, and can set the colour and chart font of your document style. In the editor the page itself keeps the app's fonts and paper.

## Slides

Any document can be a slide deck. You write it like any other document, and its headings make the slides.

- To turn it on, open **File**, **Design**, and tick **Show as slides**. Or press Cmd+K and choose the same. Untick it and the document is a page again: the text stays as it is.
- The title of the document is the first slide. A heading 1 or 2 (`#` or `##`) starts a slide with that title, and a divider (`/divider`) starts one without a title. A dashed line above the heading shows where. A heading 1 with nothing under it is a slide that opens a section. Up to three paragraphs before the first heading are on the title slide.
- Everything you can put in a document can be on a slide: charts, tables, controls, code, and columns for a chart beside its points. What doesn't fit gets smaller, down to half. Is it still too much, then the slide scrolls: split it with another heading. When the words in a chart are too small for a hall, start its R block with `#| fig-width: 4`: a plot that is drawn smaller has larger words on the slide.
- To show the rest of a slide at the next click, type `. . .` (three dots with spaces between them) on a line of its own.
- Press **Present** above the document. The slides open in a new tab. On a phone it is in the menu behind your initial, under **Search and commands**. It stands where **Preview** is for other documents: that is beside **Publish** in the side pane. Go on with the arrow keys, the space bar, a clicker, a swipe or the arrows at the bottom right, and press F or **Full screen** for the whole screen. Changes in the document show on the slides at once.
- For what you want to say, type `/speaker` under a heading and choose **Speaker notes**. While you present, press **Speaker notes** at the bottom right: a second window has your notes, this slide, the next one and the time. Keep that window on your own screen. Both windows go along with each other, in the same browser.
- For small words at the bottom, such as a source, type `/footer` under the heading and choose **Slide footer**. Before the first slide, it is on every slide that has none of its own.
- For a picture or a colour behind a slide, type `/background` under the heading and choose **Slide background**. The colours are those of your site.
- A slide with only one or two short lines and no title shows them large.
- The code of an R block isn't on the slide, only its result. To show the code too, start the block with `#| echo: true`.
- Under **Show as slides**, **Readers get** says what readers see: **Slides**, **An article**, or **An article without slide titles**. An article is one text, without the pauses, footers and backgrounds. Without slide titles, only the headings that open a section stay. **Present** shows the slides whatever you choose.
- Published, or on a view link, readers go through the slides on the page and can make them fill the screen. On a phone the slides are below each other. Your speaker notes aren't sent to readers. People who can open the document itself do see them.
- Slides look like your site: they take the colours, fonts, title size, spacing, corners and logo of your [site theme](/settings#design/theme). The colour behind your publication's name is on the first slide and on slides that open a section. Without that colour, section slides have your accent. The charts follow the design of the document. Without a publication, slides have the standard look.
- For a PDF with one slide on each page, press **Present** and print that page from your browser. **PDF** under **Export** makes a text of it. In an email the slides are a text too.
- A chapter of a book can't be slides. There are no transitions.
- Slides made in Quarto come in as slides. See Files.

## Contents beside the text

A long document can show its headings beside the text. They stay in view while you scroll, the one you are reading is marked, and a click goes to it.

- To turn it on, open **File**, **Design**, and tick **Show the contents beside the text**. Or press Cmd+K and choose the same. It is off at first, and anyone who can edit the document can change it.
- Everyone who reads the document gets it, also in the article and the view link. That changes at once, without publishing again.
- It needs two headings or more, and shows three levels of them. Make a heading with `/heading`, or with `#` and a space.
- Where there is little room beside the text, such as with the side pane open, it is a button that opens the list. On a phone the button is at the bottom right.
- Slides don't have it. A chapter of a book doesn't have it either, because the book's reader has the contents of the whole book. PDF and other files don't have it either.

## Writing together

- Several people can edit a document at once, and see each other's changes as they are made. The initials at the top show the others who are there; hold the mouse on one for the name. You don't see each other's cursors.
- You get no message when someone changes something. **History** shows who worked on each version.
- There are no suggested edits between people: comment on the text instead. Comments of readers under an article are something else: see Publishing.
- Invite people in the **Collaboration** tab: see Sharing.

## Comments

The people who can edit a document can comment on its text, guests too.

- Select some text and press **Add comment** in the bar above it. Type your comment and press Enter; Shift+Enter starts a new line. The text gets a highlight for everyone who can edit the document.
- Click the highlight to read the comment and answer it. Point at a comment to give it an emoji, or to change or delete your own. The check mark resolves it: the highlight goes away, and nothing is deleted.
- **Comments**, in the **Collaboration** tab, lists all of them, with how many are open. Click one to go to its text, or press **Resolve**. Under **Show resolved** are the ones that are done, where **Open again** brings one back. An answer does that too.
- You can delete your own comments. People with an account who can edit the document can delete anyone's. When the last comment of a thread is deleted, the thread is gone.
- People who can only view the document don't see comments. Readers never do: not in an article, a view link, a preview or an exported file.
- A comment moves along with its text, also when the AI changes the text around it. When its own words are deleted, the comment stays in the list, which says that the text is gone.
- You can comment on text, and not on a picture, a chart or an R block as a whole. A comment can have 5,000 characters, and a document 1,000 comments.
- You get no message about a new comment: look in the list. A comment isn't a version in **History**, and doesn't ask you to publish again.

## History

- The **History** tab keeps versions by itself: a new one starts after a pause of 10 minutes, or after an hour of writing. Give the current one a name with **Save version**. It shows the 200 newest. When you publish, the version that went online is named there too, such as Published, version 2.
- Click a version to read it, and press **Restore this version** to go back to it. What was there stays in the history, so nothing is lost.
- What the chat, the analyst, the help chat or an agent changed is a version of its own.
- People who can only view a document can read its history, not restore.
