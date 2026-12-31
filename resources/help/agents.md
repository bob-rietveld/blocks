# Agents: Claude, ChatGPT, Cursor and others

## Connecting one

1. Open [Settings, AI, Connect an agent](/settings#ai/agents) and copy the address.
2. In your assistant, add it as a custom connector. Some call it a remote MCP server: the common way for assistants to use another app. The page has a ready command for Claude Code.
3. The assistant opens a page of Substance that says it wants to use Substance as you. Tick what it may do besides reading and writing, and press **Allow**. If it shows a code instead, type that code on the [page to connect an agent](/connect).

Then ask it in its own chat: "make a Substance document of this", "which of my articles was read most?".

## What an agent can do

- Read and write documents, look at their plots, read our guides for R code, charts, tables and dashboards, go back to earlier versions, organise folders, give a document a design, make slides, and show a document's contents beside the text.
- Read the comments on a document, add one or answer one, and resolve them. What it writes has your name with "(agent)" behind it.
- Put a page that it made for you online, as it is or in the style of your site, make it an article on your publication, and change or delete it: see Hosted pages. "Publish this to Substance" is enough.
- Make the website of an R package from your repository on GitHub or from CRAN, and list, change and delete them. One that can run commands on your computer can send a package too: see The website of an R package.
- Put a book or an issue of your newsletter together.
- Open files and books from GitHub, and bring a whole Quarto website over from there, with the results that Quarto saved.
- Bring posts over from another blog, as private documents. From Substack or Ghost, it is quicker to import the export file yourself: see Files.
- Change your settings, make computer templates, and see how much of your month's AI is used.
- Make a draft of the home page of your publication, with its menu, footer and look, for you to see under [Home page](/settings#design).
- Have an article go online at a set time, move that time or take it back.
- Publish an article as a correction or a new version, list its versions and take an earlier one offline. See your data files, and have the web address of one checked for new data. They can't fetch the new data into the document: you press **Update** there.
- Read the comments under your articles, mark them as read, answer and delete them, block a reader, and turn comments on or off for your site or one article.
- Look at your analytics and what came of your emails, write to support, and read the answers.

## Permissions

These are off until you allow them under [Permissions](/settings#ai/permissions). They count for all your agents:

- Publish and share: articles, separate stories and their passwords, Shiny apps and dashboards on a page of their own, books and issues, hosted pages, websites of R packages, view links, inviting people. Also your address, your publication, its own domain, the plans readers pay for, which articles are only for paying readers, and the price of an article or a book that is sold on its own, its home page (also putting a design online) and site theme, the look of your emails, the welcome emails of new subscribers and whether they go out, and changes to a book that is online. Also answering a comment of a reader in your name, blocking a reader, and turning those comments on or off.
- Commit to GitHub.
- Delete documents, folders, comments of readers, hosted pages, websites of R packages and computer templates. A deleted document can be brought back for 30 days, by you or by an agent. Only you can delete one for good before that.
- See, import and remove your subscribers, and read their replies. To answer a reply in your name, an agent also needs the permission to publish and share. Agents write their answers themselves, and can't turn on notifications: a browser's permission is given on the device.

## What an agent can't do

- Run R. It can write R code, which runs when someone opens the document and presses **Update**.
- Publish a document that has controls, or R blocks that haven't run, or data together with code that readers may run. Do that in the **Publication** tab.
- Send an article or an issue to your subscribers. That is always for you. Welcome emails go out by themselves once they are on, and an agent can write them and turn them on or off with the permission to publish and share.
- Change or delete a comment.
- Upload data files or pictures into a document, post to social media, remove someone's access, change how you sign in, connect accounts, or give itself permissions.

## Looking after them

- What an agent changed is a version of its own in **History**.
- See and disconnect them under [Connected agents](/settings#ai/connected).
- If an agent says it can't do something that is listed here, disconnect it and connect it again: it may have been connected before that was possible.
- For scripts, make a [key](/settings#advanced/keys) that can read, or read and write. It is shown once. Treat it like a password. Your keys are listed there too, to delete them.
