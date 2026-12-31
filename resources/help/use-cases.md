# What you can make, and how

Each of these starts as a document. The tabs named here, such as **Publication** and **Analysis**, are in the side pane: open it with the first button above the document. The other pages have the details.

## An article with data

For a story, a blog post or an analysis that anyone can read.

1. Press **New document** and write. Add data under **Data files** in the **Analysis** tab, and R blocks with `/r`. No R? Ask the **Chat** tab for the chart you want.
2. Press **Update** above the document, so that every result is up to date.
3. Press **Publish** above the document. The first time you give your publication a name and an address.
4. Check the title and press **Publish**. The article is on your own page, `name.substance.page`.
5. To mail it to your subscribers, open **Email** in the same tab.

## An interactive article or a calculator

For "what if" questions: readers move a slider and the charts, tables and numbers follow.

1. Type `/slider` in the document and give the control a variable name, such as `rate`.
2. Use that name in your R code. Move the control to check that the results change.
3. Publish as above, and keep **Move the controls** on. Up to 10 combinations are worked out before it goes online and show at once. With more, R runs in the reader's browser, which they don't have to install or see.

To let readers point at a chart and zoom, turn on **Interactive** at the top of the R block.

## A Shiny app or a dashboard

- For yourself and the people you work with: type `/app` in a document and press **Start**. The app runs on the document's computer, and everyone who can edit the document can use it. See Shiny apps, in R.
- For readers: type `/dashboard` for a page with numbers, plots, tabs and tables that they can look through. Press **Render**, then publish the article. See Dashboards, in R.
- For readers who should be able to calculate anything, with text they type or files they add: publish the article with **Use the Shiny app** on. It needs a computer, which is awake while they use it. See Shiny apps for readers, in Publishing.
- On its own, without your site around it: choose **Shiny app** or **Dashboard** under **Publish as**. Readers get only that, as wide as the window, at its own link. See Publishing.
- For inputs that change results, an interactive article is often simpler than a Shiny app: a few inputs that change charts, tables and numbers. It can have as many settings as you like: with more than 10 combinations, R in the reader's browser works each result out as they ask. When the R reads a data file, that takes a computer above 100 combinations. It doesn't suit free text input, files from readers, or data that refreshes by itself. Use a Shiny app for those. An app that many people use all day would take more computer hours than you have: host that one elsewhere and link to it.

## A newsletter

1. Set up your publication, so that readers can subscribe on it.
2. On the home page open [Newsletters](/?show=newsletters) and press **New newsletter**. Write the issue like any document.
3. In the **Publication** tab, open **Subject and cover**, type a subject and press **Get it ready to send**. Nothing is sent yet. Look at **Preview the email**, and press **Send me a test**.
4. Press **Send by email** and then the button that says to how many people it goes, or choose **Send later**.

To greet new subscribers, write a welcome email, or a few that go out days apart, in [Settings, Newsletter, Welcome emails](/settings#newsletter/welcome).

Your subscribers' answers land in [Replies](/subscribers?show=replies). **New digest** starts an issue that lists your five newest articles.

## A book, a course or a manual

1. Set up your [publication](/settings#publishing) first: a book has its address there. Then open [Books](/?show=books) on the home page and press **New book**. Or choose **Turn into a book** on a folder, or **Make a book of it** on one long document with headings. A file from your computer becomes one with **Import** and then **Import as a book**.
2. Add chapters with **New chapter** and, if you like, parts with **New part**. In a folder every document becomes a chapter, and a folder in it a part. Drag them into order under **Chapters**.
3. Under **Details** choose a cover, a title, a subtitle and an author.
4. Press **Publish book**. Readers get a cover, contents, search, and a PDF and an EPUB to download. To show it to a few people only, such as the students of a course, create a view link with a password in its **Share** tab instead. With that link they don't see R code and can't move controls.

There are no quizzes or exercises to fill in. Readers can practise in a published chapter when you let them change and run its code.

## A presentation

For a talk, a lecture or a meeting, with charts that come straight from your analysis.

1. Write the document with a heading for each slide. Type `/columns` to put a chart beside its points.
2. Open **File**, **Design**, and tick **Show as slides**.
3. Type `/speaker` for what you want to say at a slide. Only you and the people who work on the document see it.
4. Press **Present** above the document, and there **Speaker notes** and **Full screen**.
5. Publish it, or make a view link, for people who want the slides afterwards. With **Readers get** under **Show as slides** they can read it as an article instead. See Slides, under Writing.

## A report for a client or a colleague

- To read only, without an account: create a view link in the **Collaboration** tab, with a password if you like. Readers don't see the R code.
- To work on it together: invite people under **Work on it together**, with a link, by email or by username. They can join without an account if you allow it (see Sharing).
- As a file: open **File** and then **Export** for PDF, Word, PowerPoint or Quarto.

## A website of your own

Your publication is a small website. Publish a document as a **Page**, such as About, and it becomes a link in the menu. Make the front page under [Home page](/settings#design), with its menu, footer and look: start from a page you like, a sentence or a finished page. Or let your site open with one of your pages there. To group pages in the menu, put them in a folder and show that folder in the menu. For pages that read like a website, use the layout parts in the text (a note, a button, a picture beside text, an opening with a band of colour: see Writing), and parts of the home page for links to your pages and questions.

## Work you already have

- A PDF, Word, PowerPoint, Excel, Quarto or R Markdown file, a link, or text you copied: **Import** on the home page.
- A paper or report you want to write about: import it, and say what the AI should make of it, such as a summary with its charts. See Files.
- A Quarto file or a Quarto book on GitHub: **Import from GitHub**, and commit your changes back.
- A `.qmd` or `.Rmd` file in RStudio or Positron: send it with the R package substancer.
- From your phone or mailbox: mail the story to the address of your publication and it becomes a draft. See Writing by email.
- From Substack or Ghost: make an export there and pick that file with **Import**. All your posts come over, with their pictures and dates. From a Quarto website or blog: pick its folder with **Choose a Quarto website**, or bring it from GitHub. From another blog, bring articles in one by one as Word or Markdown files. Your subscribers come over with **Import subscribers** on the Subscribers page. See Files and Newsletters.
- From Claude, ChatGPT or another assistant: connect it in [Settings, AI, Connect an agent](/settings#ai/agents). It can make a document, or put an HTML page or small app online, as it is or in the style of your site. See Hosted pages.
