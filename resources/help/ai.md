# AI and voice

## Which AI for what

| | Where | Good for | Its changes |
| --- | --- | --- | --- |
| The AI menu | In the text: `/ai`, or select text | Writing or rewriting one passage, one analysis | A suggestion that you accept or not |
| **Ask AI** | On an R block, a dashboard or a Shiny app | Fixing, changing or explaining that code | A suggestion that you accept or not |
| **Chat** | Tab beside the document | Questions about the document, larger changes, analysis | Made at once, with **Undo** |
| **Analyst** | Same tab, when the document has a computer | Longer data work, exploring files | Made at once, with **Undo** |
| **Help** | The question mark at the top right | How Substance works, and doing things in it: see The help chat | Made at once; a card first for what others see |

## How much AI there is

- The AI menu, **Ask AI**, the **Chat**, the analyst, taking the look of a website and **Suggest an answer** to a reader's reply share one allowance for your account, for each month. The help chat doesn't count.
- [Settings, Plan, Usage](/settings#plan/usage) shows how much of it you used, as a percentage. How far it goes depends on how much work your questions take: a question about a long document with large results uses more than a short one.
- When it is used up, the AI says "You've used this month's AI" and when it starts again: on the first day of the next month, by UTC. Writing, R, publishing and the help chat go on working.
- The same page shows your document computers and, when you have a publication, your subscribers.
- How much AI a month has depends on your plan: see Plans and paying.

## AI in the text

- Type `/ai`, or select text and press the AI button, and say what you want. With nothing selected, **Analyse with R** answers a question about data with code and plots.
- The change is a suggestion: **Accept** or **Revert** it. After you accept R code it runs. If it fails, the AI suggests a fix, up to 2 times, and when it works the AI explains the results. Change both in [Settings, AI](/settings#ai/code).
- **Ask AI** on an R block (Ctrl+J, or Cmd+J on a Mac) can change, simplify, comment or explain its code, add a plot, or add a control for one of its settings. After an error it offers **Fix the error**.
- **Ask AI** on a dashboard or a Shiny app (the same keys) changes that dashboard or app in its own block: say what you want, or pick **Add a plot**, **Improve the layout** or another suggestion. In an empty block it writes a whole one. The lines that change are marked in the code. After **Accept**, the dashboard renders or the app starts again by itself when the document's computer is on. If that fails, the AI suggests a fix, as for R code, and **Fix with AI** is under the error.
- "The AI couldn't do this": press **Try again**, or say it in other words.
- Your standing wishes, such as a style of code, go in [Settings, AI](/settings#ai), up to 4,000 characters. The AI menu and the **Chat** follow them, for you only. The analyst and the help chat don't.

## The chat

- The **Chat** tab of a document answers questions about it and, if you may edit it, changes it. Select text first to talk about just that.
- Its changes go straight into the text. Each has a card that shows what changed, with **Undo**. If the text was changed since, Undo can't work any more: use **History**.
- R code it writes runs at once, where the document runs R, and it reads the results. A dashboard it writes is rendered at once when the document's computer is on, and it mends one that stops with an error. The chat also looks at the plots it drew, and mends one that is hard to read. **Ask AI** hears which words in a plot cover each other, run off the edge or are too small, and suggests one fix.
- When the document has a computer, the chat can download data with R and add it to the document's data files. See Data files.
- It can't search the web or use outside services. When a request needs that and the document has a computer, it shows a card with the request and the button **Ask the Analyst**: press it, and the analyst starts on it. Without a computer it says how to get one.
- If you can only view the document, the chat answers questions, and changes nothing.
- For a document that the AI wrote from an imported file, the chat still has that file: ask for another table or chart from it. See Files.
- **See the document before this answer** opens the version from before, where you can restore it.
- The conversation is only yours. It is kept until you close or reload the page, or press **New chat**.
- If an answer doesn't come, **Try again** sends the same question.
- For one question it can run R up to 6 times. There is no limit to the number of questions in this chat, other than your month's AI.

## The analyst

- When a document has a computer, people who can edit it also have **Analyst** in the **Chat** tab, next to **Chat**: Claude working on that computer. It can explore the data files, install packages and test code before it answers, and it can change the document. Data that it downloads it can add to the document's data files.
- It keeps going when you close the page, for up to 15 minutes for an answer. R blocks that it adds run when someone who can edit has the document open.
- Everyone who can edit sees the same conversation, and it is kept. **New conversation** ends it for all. It can also start over when the people who run Substance choose another AI model; what the analyst did in the document stays.
- One Claude model works on a whole conversation, and the top of the conversation says which. The people who run Substance choose it, or let your first question decide: then harder work gets a stronger model. It doesn't change halfway, so when small questions turn into hard work, press **New conversation** and ask for that work first. A stronger model uses up your allowance faster.
- It works without stopping to ask. It has guides of ours for R code that runs, charts, tables and dashboards; the **Chat** and **Ask AI** follow the same ones. The people who run Substance can change those guides, and give the analyst instructions, skills of their own (how to do one kind of work) and tools of other services. A skill of theirs can count for the **Chat** and **Ask AI** too. These are the same on every computer, whichever template it has. Writers can't add their own yet.
- When it uses a tool of another service, what it asks that service goes there, and that can include something from your document or data. The steps in the chat show which tools it used.
- It has a daily allowance for each person, and one for everyone together. How far it goes depends on how much work your questions take. When it is used up it says so, and it starts again at midnight UTC. The **Chat** goes on working. What the analyst uses also counts for your month's AI: see How much AI there is.

## What the AI sees

- The text of the document, its code and the saved output, and the names, columns and number of rows of its data files.
- Data files themselves aren't sent. But the AI does see what R prints, and when it runs code to look at the data, that can be rows of it. In the **Chat** it also gets pictures of the plots that its own code drew. Keep that in mind with personal or secret data.
- A file you import only goes to the AI when you ask it to write something from it. Then it gets the text and the pictures, and the pages of a PDF, with every question in that document's chat.
- The analyst works with the files on the document's computer.
- **Suggest an answer** (see Replies from readers) sends the reader's name and what they wrote, the email they replied to, up to 5 answers you sent before, and your publication's name and description. The reader's email address isn't sent.
- The AI is Claude, made by Anthropic. The people who run Substance choose which model of it. They can also let the difficulty of each question decide. Then what you ask in the AI menu, the **Chat** or the first message to the analyst also goes to TypeSafe, whose model Jev judges it, together with the text of your document (its first 20,000 characters), the code and results in it, and what you selected. Your data files don't go there. The AI can make mistakes, so check results that matter.

- The AI only works when you ask it something. If you never use it, it doesn't get your documents.

## Voice

- Press the microphone at the top right, or Alt+Shift+V, and speak. It is there on every page of the app when speech is set up. If nothing happens, allow the microphone for the site in your browser.
- What you say goes to the help chat, which opens with your words and answers or does it: "how do I publish this?", "open my penguins document", "make a page called Field notes", "run everything", "make this paragraph shorter".
- A request about the text or data of the open document goes on to the **Chat** tab beside it, which makes the change with **Undo**.
- What needs a card, such as publishing, a commit or deleting, waits for you to press the button. You can't approve it by voice.
- **Dictate** (Alt+V, or say "dictate") writes your words where the cursor is: in a document, a title, a chat or another text field. Say "new paragraph", "new line", "scratch that" or "stop dictating". "Hey Substance, …" asks the help chat for one thing without leaving dictation.
- "Stop listening" and "undo that" work at once. So do "accept" and "reject" while a suggestion of the AI menu waits.
- It understands many languages. **What can I say?** has examples and the choice of language. Answers come as text; Substance doesn't speak.
- In [Settings, AI, Voice](/settings#ai/voice) choose who turns speech into text: Reson8, a service in the Netherlands, or Substance's own machine when it is there. Neither keeps the sound.
- It stops by itself after 90 seconds of silence. If it says that you started voice too often, wait a few minutes.
