# Files: importing, exporting and working from elsewhere

## Importing

- Press **Import**, on the home page or in a folder. It is one window for everything: press **Choose files**, drop files in it, or paste something under **Or paste a link, text or code** and press **Go on**. Substance sees what it is, and asks when there is something to choose.
- A document is made of a PDF, Word, PowerPoint, Excel, OpenDocument, RTF, EPUB, Markdown, Quarto (`.qmd`) or R Markdown (`.Rmd`) file. Pick several at once and each becomes a document, or all of them together a book. Footnotes stay footnotes from Quarto, R Markdown and Markdown, and become ordinary text from other files. You can also drop the files on the list, or on a folder, without opening the window.
- It asks what you want to do with the file: make a document or a book of it, or have the AI write something new from it (see below). It doesn't ask for data files alone. The AI doesn't write from Quarto, R Markdown and Markdown files.
- With a link, Substance fetches what is there: a file, such as a PDF or a CSV, is imported like one you pick, and of a web page it makes a document with its text and pictures. A page that needs you to sign in can't be fetched, and neither can a page in Claude or ChatGPT: copy its code instead.
- Pasted text becomes a document, a table copied from a spreadsheet becomes a data file, and R code becomes a document with that code. So does an R script (`.R`).
- For an HTML file or pasted code of a page, it asks how it should look: **In the style of your site**, **Keep its own look**, or **Make a document of its text**. The first two put it online as it works now, and the first also puts your site's menu and footer around it. A document can be edited, but the scripts and the look of the page are gone. See Hosted pages. A ZIP file with a website, a PDF and a picture can go online as well.
- For a document with the whole text, press **Import as a document**, or **Import as documents** for several. For a book, press **Import as a book** (see below).
- A CSV, TSV or Parquet file becomes a document with the file under **Data files** and a block of R that reads it: press **Run everything** there. The file stays in your browser, unless the document has a computer (see Data files and computers).
- The limit is 50 MB a file and 100 files a day; for data files it is 2 GB. The text of a Quarto, R Markdown or Markdown file can be about 900 KB.
- From a PDF you get text, tables and figures. Equations come out as loose letters. A PDF with scanned pages can't be imported: take those pages out first. Look the result over.
- A file with a password can't be read: save a copy without one. From an old `.ppt` file tables and pictures are lost: save it as `.pptx` first.
- With a Quarto or R Markdown file, pick its data files, images and `.bib` file at the same time. Code becomes R blocks, tabsets become tabs, callouts become notes, `params` with an `input` become controls, other `params` become values, and footnotes, citations, numbered captions and references such as `@fig-cars` stay what they are: they keep counting by themselves, and the works you cite are under **References**. An equation can't hold an R value, so one in a sentence is split around it; where that isn't possible, the notice says so. Nothing runs by itself: press **Run everything** in the new document.
- A Quarto file that makes slides (`revealjs`, `pptx` or `beamer` as its first format) is recognised as a slide show, and Substance asks what to do with it: **Import as slides**, **Import as an article**, or **Import as an article without slide titles**. An article is one text for readers; without slide titles the text runs on, and only the titles that open a section stay. You can present the slides whatever you choose, and change your choice later (see Slides, under Writing).
- With slides come their columns, pauses (`. . .` and lists that come in point by point), speaker notes, footers, and the colours and pictures behind them. A colour becomes the nearest one of your site. The theme, transitions, animations, highlighted lines of code, and videos or web pages behind a slide aren't followed, and a thing with an exact place on the slide goes below the rest.
- For a Quarto or R Markdown file on GitHub, paste its address: the images and data files beside it come along.
- A PowerPoint file becomes a text: tick **Show as slides** and give each slide a heading (see Slides, under Writing).
- Quarto extensions, shortcodes and citation styles other than Chicago author-date aren't followed.
- A notice above the new document says what didn't come along.
- Importing from Google Docs or Notion directly isn't possible. Download the document as Word or Markdown first.

### Importing a book

- Press **Import as a book** after you pick the file, or several files for one book. It reads them and shows the headings under **Parts and chapters**.
- Beside each heading, choose what it becomes: **Part**, **Chapter**, **Inside chapter** (it stays a heading in the text) or **Leave out**, for a table of contents or an index. To do all at once, choose under **Cut the text by**, such as **Main headings are parts, the ones below them chapters**.
- At first the main headings are chapters, and headings such as "Part 2" are parts. Text right under the heading of a part becomes the first chapter in it.
- Of several files, each becomes a chapter, in the order of their names. A file called something like "Part 1" becomes a part, with its headings as chapters.
- Fill in the **Title of the book** and press the button below, which says how many parts and chapters there will be. The book is private until you publish it. Without a publication it becomes a folder, which you can turn into a book later.
- To add to a book you have, open the book or one of its parts, and choose **Import** in the menu beside its name. **Import as parts and chapters** puts them last in there.
- Chapters run their code each by itself. If you cut one Quarto file into chapters, code that uses something from an earlier chapter won't find it. A data file goes to every chapter whose code reads it.
- HTML pages and Jupyter notebooks can't become a book.

### Having the AI write from a file

- After you pick a file, say under **Write something new from it** what you want, such as "a summary of this paper with all its charts", or choose one of the ideas below it. Press **Write it**.
- The AI reads the file and looks at its pictures, and writes a new document while you read along in the **Chat** tab. Keep the page open until it is done. If it stopped, open the document and press **Go on writing**.
- Charts are drawn again in R when their numbers are in the file. When a value can only be read off the chart, the AI is told to say that it is an estimate. Charts it can't draw again, such as those with many points, come over as the original picture. It doesn't have the data behind a paper, only what the paper shows.
- Compare the numbers with the original before you publish. The AI can misread a table or a chart.
- Pick up to 5 files to have one document written from all of them. The AI reads about 300,000 characters of text together, looks at 20 pictures, and sees the pages of PDFs of up to 60 pages together. A notice says when only the first part of the text was used.
- The files stay with the document, so you can ask for more later: "add table 3", "make this shorter". Only people who can edit the document can ask about them, and readers never get them. They are deleted with the document.

## Moving a blog from Substack or Ghost

- First get the export file of your old blog. In Substack: **Settings**, **Exports**, **Create new export**. In Ghost: **Settings**, **Import/Export**, **Export**.
- Pick that file with **Import** on the home page. A Substack export is a `.zip` file: leave it packed. If your Mac unpacked it, right-click the folder and choose Compress. A Ghost export is a `.json` file.
- It says how many posts it found. Every post becomes a private document in a new folder, **From Substack** or **From Ghost**, with copies of its pictures. Turn off **Import the drafts too** if you don't want those. Then press the button, such as **Import 12 posts**, and keep the page open until it is done.
- For Ghost, also type the **Address of your Ghost site**. The export doesn't hold the pictures: they are fetched from there, so import before you close the old site.
- Each post keeps its date and the end of its address when it is published here. The start of the address changes, so old links don't lead here by themselves. Substack can't forward a `.substack.com` address: write a last post there that says where you are now.
- With **Put the published posts online right away**, the posts that everyone could read are published at once, on your publication. Set that up first, in [Settings, Publishing](/settings#publishing). Nobody gets an email. Without it, publish each one when you are ready, in its **Publication** tab.
- Posts for subscribers or paying readers only are imported too, but they always stay private at first. Publish one only when you are ready: for everyone, or for your paying readers here with **Only for paying readers** (see Paid subscriptions, under Publishing).
- Videos, audio and posts from social media become links. Polls and buttons to subscribe or share are left out. Links from one post to another still lead to the old blog.
- Pick the same file, or a newer export, again and only the posts that aren't here yet are imported.
- Comments and payments don't come along. Your subscribers come over separately, with **Import subscribers** on the [Subscribers](/subscribers) page. See Newsletters. The limit is 200 MB for the file and 2,000 posts a day.
- For a blog made with Quarto, see the next part. From another blog, bring articles in one by one, as Word or Markdown files, or ask an agent that is connected in [Settings, AI, Connect an agent](/settings#ai/agents) to do it.

## Moving a Quarto website or blog

- Press **Import** on the home page and then **Choose a Quarto website**, and pick the folder of the site: the one with `_quarto.yml` in it. Dropping that folder on the window or on the list does the same, and so does a ZIP file of it.
- Is the site on GitHub? Press **Import from GitHub**, choose the repository, and pick the line that says **Whole website**.
- It says how many posts, pages and drafts it found. Each becomes a private document in a new folder, such as “From Ann’s blog”. Turn off **Import the drafts too** if you don't want those. Then press the button, such as “Import 12 pages”, and keep the page open until it is done.
- No code runs. Plots, tables, numbers in the text and interactive widgets are the ones that Quarto saved, in `_freeze` or `_site`. So run `quarto render` first, and pick the folder with its `_site` folder in it. On GitHub the `_site` folder is often left out: then only posts with `freeze` in their settings have results.
- A post without saved results is imported with its code. Open it, press **Run everything**, and publish it after that.
- With **Put the posts and pages online right away**, everything but the drafts and the posts without saved results is published at once. Set up your publication first, in [Settings, Publishing](/settings#publishing). Nobody gets an email. Without it, publish each one when you are ready, in its **Publication** tab.
- Each post keeps its date, its author, its description, its image and the end of its address. Readers see the code when they saw it on the old site. Links between the posts lead to the new ones.
- An old address such as `/posts/cars/` or `/posts/cars.html` leads to the post here. So with your own domain on your publication, old links go on working (see Your own domain, under Publishing). Quarto Pub and GitHub Pages can't forward an address of theirs: write there where you are now.
- Page lists, such as the front page with your posts, are left out: your publication has its own. So are the theme, the menu, categories, comments and an RSS feed at the old address. Python and other code is shown with its results, but can't run here. Notebooks (`.ipynb`) come along with their results.
- CSV, TSV and Parquet files that the R code reads are added under **Data files**.
- Import the same site again and only the pages that aren't here yet are added. What you wrote in the meantime stays as it is. Documents from a website on GitHub aren't linked to it, so there is no **Commit** back to the old file.
- The limits are 1,000 pages for a site, 2,000 posts a day, 10 MB for a picture and 6 MB for an interactive result.

## Exporting

- In the **File** tab, open **Export**: **PDF** and **Quarto (.qmd)** work for every document. **Word** and **PowerPoint** are made on the document's computer, so give it one first: press **Give it a computer** there, choose a set of packages such as **Tidyverse**, wait until it has started, and export.
- The R code is left out of the PDF, Word and PowerPoint file unless you tick **Show the R code in the finished document**.
- The PDF is made in your browser and shows the saved results. The first one takes a little longer, because the browser fetches what it needs for it.
- The Quarto file holds your text and your R code. Tick **Keep the design of Substance in the Quarto file** to add the look of its web page and plots, which is some 180 lines of styling.
- Of a document that shows as slides, the Quarto file makes slides too (`revealjs`), with your speaker notes. A PowerPoint file has a slide for each heading of any document, with the notes; its slides have room for two columns, so a third goes under the second.
- With the R code in a PDF, a long line of code goes on below, indented.
- A Quarto file doesn't hold your data. Put the data files in the same folder to run it.
- A book is downloaded from its cover, as one PDF or as an EPUB for e-readers (see Books). To get an EPUB of one document, put it in a book.
- To print a document, print its PDF. There is no LaTeX file, and you can't use a Word template of your own.
- **Open the reading page** has **Save as HTML** (one file with the plots in it), **Print** (the web page, through your browser's print window) and **Copy to Google Docs**. That copies the text: open the new, empty document and paste. From there you can also download it as a Word file.

## GitHub

- Where it is set up, connect your account in [Settings, Advanced, GitHub](/settings#advanced/github) and choose which repositories Substance may use. If a repository isn't in the list, press **Give Substance access on GitHub**.
- **Import from GitHub**, under **Import** on the home page, opens a `.qmd` or `.Rmd` file from a repository as a document. It also brings a whole book or a whole website over.
- To put a document that began here on GitHub, open **GitHub** in its **File** tab, choose the repository, the branch and a file name, and press **Commit**.
- From then on **Commit** writes your changes to the file, as you, and **Get changes** brings in what others changed. Only the blocks that changed are written. A work you cite for the first time is added to `references:` at the top of the file; your `.bib` file stays as it is. If you both changed the same, choose **Keep mine** or **Use GitHub's**, or press **Open a pull request**.
- When the branch is protected, which means that GitHub lets nobody write to it directly, changes go in a pull request. A new file needs a branch that isn't protected.
- Data and results aren't committed. People you share the document with can read it, also when the repository is private.
- A whole book goes to GitHub at once: see Books.

## From RStudio or Positron

- The R package substancer sends a `.qmd` or `.Rmd` file to Substance. Install it with `pak::pak("bob-rietveld/substancer")`.
- `substancer::send("report.qmd")` makes a private draft, and with `publish = TRUE` an article. Interactive tables, maps and charts come along. The first time, your browser opens and asks for permission. To publish, set up your publication first.
- There are menu items too, **Send draft to Substance** and **Publish to Substance**: in RStudio under Addins, in Positron through the Command Palette, "R: Run RStudio Addin".
- Your R runs on your own computer. Substance gets the text, the code and the results; your data files stay with you.
- Sending again updates the same document. Keep the file `_substance.yml` that it makes next to yours. If someone changed the text in Substance since, `send()` stops and says so; `overwrite = TRUE` replaces it, and the history keeps what was there.
- For a slider, give a setting at the top of the file an `input`: `rate: {value: 5, input: slider, min: 1, max: 10, step: 1}`. Use `params$rate` in the code. `select`, `radio` and `checkbox` work too.
- With `data = TRUE` readers can run your code in their browser. The data files it reads go along, 25 MB together and 20 MB each, and every reader can download them. It asks you first.
- A whole package can have a website on your publication: see The website of an R package.
- The [guide for R users](/r) has more.

## Writing by email

- Where it is set up, [Settings, Write by email](/settings#publishing/email) shows the address of your publication for this, such as `name@mail.substance.page`. You need a publication and a confirmed email address.
- Mail a story or a document to it from your own address, and it becomes a private draft. You get a link back. Nothing is published by email.
- For a story in the email itself, the subject becomes the title. With documents attached, each one becomes a draft with its own title, up to 10, and the text of the email isn't used.
- For a book, add `+book` to the name in the address, such as `name+book@`, or start the subject with "Book:". Several files become its chapters, in the order of their names; one long file is cut at its headings. The subject is the title. With the title of a book you have, the chapters are added to that one.
- Nothing came? Mail from any other address than your own is ignored, without an answer. Look under **Latest emails** in the same settings. If your mail service couldn't prove that it was you, you get an email to confirm it, or press **I sent it, make the draft** there. A mail that failed the check isn't used, and the page says so.
- The figures of a PDF are added when you first open the draft, so wait a moment before you type. For a book from one long PDF they don't come: import that PDF in Substance, and make a book of the document.
