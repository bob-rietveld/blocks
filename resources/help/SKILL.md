---
name: substance-help
description: What Substance can do, what it can't, and how people use it. Read it before answering a question about using Substance, writing about a feature (website, FAQ, release notes), or adding, changing or removing a feature or the name of a button.
---

# How Substance works

Substance is a place to write with data and publish what you find. A document holds text, blocks of runnable R code with their output and plots, diagrams, equations and controls such as sliders. People write together in a document, share it by link, or publish it: as an article, a page, an issue of a newsletter or a chapter of a book, on a public website of their own, where readers can move the controls and subscribe by email.

This folder is the one description of the features. The help chat in the app gets all of its pages, except this one, and answers from nothing else (`src/lib/help`). The website takes its names and limits from it.

## Which page has it

| File | About |
| --- | --- |
| [use-cases.md](use-cases.md) | What people make (article, calculator, newsletter, book, report, website), step by step, and when a Shiny app or controls suit |
| [start.md](start.md) | Accounts, a first document, home page, folders, the bar, Cmd+K, settings, getting help, price |
| [writing.md](writing.md) | The editor, shortcuts, columns, tabs, notes, equations, footnotes, figure numbers, citations, diagrams, controls, slides and presenting, side pane, design, working together, history |
| [r.md](r.md) | R blocks, packages, tables, plots, interactive plots, Shiny apps, dashboards, `#|` options, keeping results up to date |
| [data.md](data.md) | Data files, where data is, computers for documents, templates |
| [ai.md](ai.md) | Which AI for what, the AI menu, the chat, the analyst, what the AI sees, voice |
| [help-chat.md](help-chat.md) | The help chat: asking, doing, when it asks first, what it can't |
| [agents.md](agents.md) | Claude, ChatGPT and others: connecting, permissions, keys |
| [publishing.md](publishing.md) | The publication, articles and pages, comments, interactive articles, analytics |
| [newsletters.md](newsletters.md) | Subscribers, welcome emails, sending by email, newsletters, audiences, replies |
| [books.md](books.md) | Making, publishing and sharing books, the reader, a book on GitHub |
| [sharing.md](sharing.md) | People, view links, passwords, who can do what, social media |
| [hosted-pages.md](hosted-pages.md) | HTML pages, websites, PDFs and pictures put online as they are, also from Claude and ChatGPT |
| [packages.md](packages.md) | The website of an R package on a publication: converted or hosted (pkgdown), GitHub, versions |
| [files.md](files.md) | Importing, exporting, GitHub, sending from RStudio, writing by email |
| [troubleshooting.md](troubleshooting.md) | By what someone sees or a message says: what to do |

## Words

Use these for the same things everywhere, in the app too.

- **Document**: what people write in. A published copy of it is an article, a page, an issue or a chapter.
- **Publication**: someone's public website, at `name.substance.page`.
- **Control**: a slider, choice or switch. **R value**: a result inside a sentence.
- **Data file**: a CSV, TSV or Parquet file of a document. **Computer**: the server that runs R for one document.
- **View link**: the private link to read a document or a book. **Invite link**: the link to join one.
- **Hosted page**: a finished file from elsewhere that is online as it is. It isn't a document or an article.
- **Subscriber**: someone who gets the emails. **Reader**: anyone who reads.

## Answering from it

- Read the page, and don't answer from memory: names and limits change.
- What isn't in it, Substance most likely can't do. Say that you don't know rather than guess, and point to `/support`.
- Some things show only where they are set up: GitHub, social media, writing by email, voice, hosted pages. The pages say "where it is set up".

## Changing it

**When a feature changes, its page changes in the same pull request.**

1. Search all pages for the feature and the old names: `grep -rn "old name" help`. A change can touch use-cases.md and troubleshooting.md too.
2. Read the component and its limits, and write what is on the screen. Don't write from the plan or the pull request's text.
3. Remove sentences such as "isn't possible yet" that are no longer true.
4. If the help chat or agents get or lose something, change help-chat.md and agents.md.
5. Run `npm run test:help`. It checks links, names in bold against the code, and limits against their constants. For a new limit that people run into, add a line to `LIMITS` in `scripts/help-test.ts`. A new page goes in the table above.

How to write in these files:

- Say what a person does and what they then see, for someone who opens Substance for the first time. Start with what most people want, and end with limits.
- Put the names on the screen in **bold**, exactly as they are there, and nothing else. Use a heading or plain words for emphasis.
- Link to pages of the app by their path, such as `[Settings, AI, Voice](/settings#ai/voice)`. Name another page of the guide in words ("see Books"), because the help chat can't link to it.
- Say plainly what isn't possible, and the nearest thing that is. No plans or promises.
- Say each thing on one page, and point to it from the others. troubleshooting.md is the exception: there it starts from what someone sees.
- Leave out code of the app, keys and how the server is set up.
