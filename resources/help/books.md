# Books

A book is a folder that readers go through from cover to cover. Every document in it is a chapter, and a folder in it is a part with chapters of its own. A folder in a part is a subsection.

## Making one

- Set up your [publication](/settings#publishing) first.
- Open [Books](/?show=books) in the side menu of the home page and press **New book**, or press Cmd+K and choose it. Give it a title; its address follows. Or open a folder and choose **Turn into a book** in the menu beside its name. A folder that is inside a book, or that holds one, can't become a book.
- One long document becomes a book with **Make a book of it**, in the menu at the end of its row. It is cut at its highest headings, each one a chapter; headings such as "Part 2" become parts. It needs at least two such headings. The document itself stays as it is, and its data files don't go along.
- A Word, PDF, EPUB, Quarto or Markdown file, or several together, become a book with **Import** and then **Import as a book**. You choose which headings are parts and which are chapters. See Files.

## Chapters and parts

- Add a chapter with **New chapter** on the book's page, or drag a document onto the book in the side menu. Add a part with **New part** beside it. In the menu of a part are **New chapter here** and **New subsection**.
- Under **Chapters**, drag them into the order in which they are read, or use **Move up** and **Move down** in their menus. Drop a chapter on a part to put it in there, or under the list to put it last. A part's own chapters come before its subsections.
- The title of a chapter is the title of its document. The title of the book is its name at the top of the page: click it to change it, or use **Title** under **Details**.
- Each part and subsection opens with a page of its own. Choose **Edit its page** in its menu, or open the part and go to **Its page**, to give it a title, a picture, a subtitle and a short text. All but the title are optional.
- To take a chapter out, choose **Move to…** in its menu. Readers then lose it, until you publish it in another way. **Delete chapter** deletes it for everyone; you can bring it back from [Recently deleted](/?show=deleted) for 30 days. Deleting a part keeps its chapters in the book.
- A book holds up to 300 chapters.

## Details

- Under **Details** you choose a cover, a title, a subtitle, an author and the address. Without a cover the book gets a drawn one. The address is `name.substance.page/book`. It follows the title until you type one of your own, and can't be changed once the book has been published.
- **On the front page** shows its cover above your articles, and **In the menu** adds a link beside your pages. With both off, people need its address to find it. The book itself has a look of its own, without the name, menu or footer of your publication.
- **Download it as a PDF or EPUB** gives readers a button for each on the cover. It is on at first, and one switch for both. For a file of a book that isn't published, open its view link.
- Under Selling it you can type a price in euros, once your Stripe account is connected. Readers then pay once to read the chapters, and everyone else sees the cover and the contents. See Paid subscriptions, under Publishing.

## Publishing it

- **Publish book** puts its chapters online. Keep the page open until it is done. Later edits stay private until you press **Publish changes**, or publish one chapter from its own **Publication** tab.
- The order, the name, the details and the pages of the parts change for readers right away.
- Some chapters have to be published from their own **Publication** tab: those with controls, and those with data and code that readers may run. A chapter with R blocks that haven't run has to be opened and updated first. When you press **Publish book**, the page names the chapters that aren't ready and asks whether to publish without them. The list says it too, as **Draft, code hasn’t run**. One that was online before keeps its old text. At least one chapter has to be ready.
- A chapter can go online at a set time: plan it from its own **Publication** tab (see Publishing at a set time, under Publishing). **Publish book** leaves such a chapter out and says so. Readers can open it from its time on, once the book is published too. A whole book can't be planned.
- On the home page a book is one row, without its chapters. Chapters aren't in your list of articles, the feed or emails either. A document in a book can still be published as an article, a page or an issue as well: choose that under **Publish as**. It can't be a separate story.
- **Unpublish** asks first, and then takes the whole book offline, but not its view link. **Turn back into a folder** takes the book offline and turns off its view link, and keeps the documents. Deleting the folder of a book also ends it, and its documents move up a level.

## Showing it to a few people

- Open the book's **Share** tab and press **Create view link**, or **Create a link with a password**. It works for a book that isn't published too. The link is at your own address (see Sharing), and its cover says **Shared by link, not published**.
- The link opens the whole book as it is now, with unpublished chapters and your latest edits, but without the R code. Controls can't be moved there. People need no account.
- You can email it from there, change the password, or turn it off.
- Chapters have no view link of their own: the one for the book opens them all. A link that a document had before it came into the book keeps working until you turn it off.

## What readers get

- A cover with the contents, as a **List** or as **Pages**, which shows a small preview of each one. Then one page per part, subsection and chapter. They go on with the links, the arrow keys, or a swipe on a phone.
- The contents beside the text, a search through the whole book, and a dark theme. The book remembers which chapter they were in, on that device.
- **Download PDF** on the cover, which makes the whole book as a PDF, with page numbers in the contents. In the PDF a control shows its published value.
- **Download EPUB** next to it, for an e-reader or an app such as Apple Books. For a Kindle, send the file with Amazon's Send to Kindle. The reader chooses the letters and their size, so there are no page numbers. Equations stay equations, plots are pictures, and a control shows its published value.

## A book on GitHub

- Where GitHub is set up, a book can live in a folder of a repository, as a Quarto book: one file for each chapter, and one with the title, the parts and the order. Quarto can build it from there too.
- For a book that began here, open its **Share** tab. Under **GitHub**, choose the repository, the branch and a folder, and press **Commit**. For a book that is on GitHub already, press **Import from GitHub** on the home page and pick the line marked **Whole book**.
- From then on the **Share** tab lists what changed since the last commit. Click a line to see the change. **Commit** sends all of it at once, as you, with your message. When the branch is protected, your changes go in a pull request.
- The whole book is committed, also chapters you haven't published. Publishing and committing are separate.
- **Get changes** appears when someone changed the book on GitHub. It brings in new texts, chapters, parts and their order. If you both changed the same, choose **Keep mine** or **Use GitHub's**, or press **Open a pull request**.
- A chapter that was taken out on GitHub moves out of the book, next to it, and isn't deleted. A chapter you take out here is deleted on GitHub with your next commit.
- Chapters of such a book have no **Commit** button of their own. If a document was linked to a file of its own before, the book's link takes its place.
- Subsections stay in Substance, because Quarto books only have parts. On GitHub their chapters are in the part itself.
- Jupyter notebooks stay on GitHub, in their place in the order.
- **Unlink** ends it, and leaves the book and the files as they are.
