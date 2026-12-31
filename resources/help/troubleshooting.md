# When something doesn't work

## R

- "object not found": the object is made in a block below, or nowhere, or its name is spelled differently. A block sees only what the blocks above it make.
- "could not find function": add `library()` for its package to the block.
- An error under a block: press **Fix with AI** under it. It reads the error and suggests a change, which you accept or not.
- **Not on this device**: the data file is on another device or with someone else. Add your copy under **Data files** in the **Analysis** tab.
- Blocks stay **Outdated**: press **Update**. If a plot keeps an old look after the design changed, it was drawn before plots followed the design by themselves: use **Run everything** once.
- A run takes too long: press **Stop**, where **Run** was.
- R behaves strangely: reload the page. On a computer choose **Restart R** in its menu.
- **A block above failed**: this block needs something that a block above it makes, and that one gave an error. Repair that one and run it.
- "This run was lost" or "R stopped unexpectedly": R on the computer started again and is empty. Press **Run everything**. If it keeps happening, the data may be too large: summarise it sooner.
- **Computer failed**: open its menu and choose **Try again**.
- "All document computers are in use right now": R still runs in your browser. Try again later.
- I can't press **Run**: you can only view this document. Ask its owner for **Can edit**.
- A table or map shows as a picture, or as a note to open the page in a browser: that is what emails, PDFs and Word get. On a page it changes into the real thing once it has loaded.
- "This widget holds too much data to show": a widget can be about 6 MB. Summarise or sample the data first.
- A Shiny app says "there is no package called": put `library()` with the package in an R block of the document and run it, then press **Start** again. Or add the package to a computer template and choose that in the computer's menu.
- A dashboard didn't render: the block shows what R or Quarto said. For "there is no package called", add the package to a computer template, choose that in the computer's menu and press **Render** again.
- A Shiny app is grey and doesn't react: it lost its connection, or nobody touched it for half an hour. Press **Reload** under it.
- "This computer is from before there were apps": it is getting them. A computer brings itself up to date when nothing runs on it, which takes a few minutes: try again then. If the message stays, turn the computer off and on again.

## Writing and sharing

- My document is gone: look in this order. Are you signed in to the right account (see Accounts and mail)? Is it in **Your documents** or **Shared with you** on the home page? The search field looks at titles, not text. If someone shared it with you, they may have removed you or deleted it. Did you delete it yourself? Then it is in **Recently deleted** for 30 days. If the document is there but the text is gone, open **History**.
- An image doesn't come in: it can be PNG, JPEG, GIF or WebP, up to 10 MB. The line above the text says what is wrong. Data files go in the **Analysis** tab, not in the text.
- "You're offline" or "Can't reach Substance": keep the page open. What you write is saved when the connection is back.
- "This document isn't here": it was deleted, or you don't have access to it. Ask its owner to invite you, with an invite link or by email. Check that you are signed in to the right account.
- Someone I sent a link can read the document but not write in it: that was the view link, which is only for reading. Send the invite link from **Work on it together** in the **Collaboration** tab instead (see Sharing).
- Someone I invited doesn't want to make an account: tick **People can join without an account** under **Work on it together**, and they join with only their name (see Sharing).
- Someone I invited by username says no email came: it only goes to people who confirmed their email address in Settings, and at most once a month for the same document. The document is under **Shared with you** on their home page either way.
- A view link says it was turned off: ask for a new one. A link that is made again has another address.
- I lost text: open **History** and restore an earlier version.
- I deleted a document: open [Recently deleted](/?show=deleted) in the side menu of the home page and press **Restore**. That works for 30 days. After that, or after **Delete for good**, it can't be brought back.

- A hosted page looks different or stays empty: it may need something that isn't in the file. Ask Claude or ChatGPT for "one HTML file that works by itself", and use **Replace the file** or **Paste new code**. When it says "This page has a problem", the React code has a mistake: give that message to the assistant that wrote it.
- "This .zip file has no page to start with": put a page called `index.html` at the top of the ZIP file, not in a folder deep inside it.
- A hosted page works on its own link but not on your publication: there it can't keep anything in the browser, and it can't find files that it links with a slash in front. See Hosted pages, On your publication.
- A hosted page "was taken offline": its settings, under [Hosted pages](/?show=hosted), say why. If that is a mistake, [write to us](/support).

## Publishing

- Readers don't see my changes: press **Publish changes** above the document. When that button says **Open**, they have the latest version.
- **Publish** can't be pressed: the controls have too many combinations. They need something that R in the reader's browser can't use, such as a data file. Use larger steps or fewer options, or turn the document's computer on, which then works the results out as readers ask. See Interactive articles, in Publishing.
- Readers don't see a Shiny app in an article: turn the document's computer on, tick **Use the Shiny app** under **What readers can do** and publish again. If its place says that it can't be used, the computer is off or its hours are used up. If it says that the computer is getting ready, wait a few minutes.
- A reader moves a control and it says the computer is off, or didn't answer: the article's controls are worked out by the document's computer. Turn the computer on above the document, and look at your computer hours in [Settings, Plan](/settings#plan).
- A reader moves a control and it takes a while: R is starting in their browser. That happens once for each visit. See Interactive articles, in Publishing.
- Publishing stops with an R error: the code fails for one of the values of a control. The message says which.
- A chapter doesn't go online with the book: open it and publish it from its own **Publication** tab.
- There is no **Email** line in the **Publication** tab: publish the document as an article first. A separate story can't be emailed to subscribers: send its link yourself. Only its owner can send it. An issue of a newsletter is sent from the top of that tab. Pages and chapters can't be sent.
- **Send by email** can't be pressed: press the button to update first if there are newer edits, or choose others under **To** if nobody fits your choice.
- "Your subscribers get two emails in 24 hours at most": the page says from when this one can go. Plan it with **Send later**. One that you planned counts at the time it goes out.
- A new subscriber gets no welcome email: look in [Settings, Newsletter, Welcome emails](/settings#newsletter/welcome) whether it is on. It goes when they confirm, only to people who subscribed after you turned it on, and once. People you import get none.
- A reader gets no mail to confirm: look in the spam folder. An address that bounced before gets no more mail.

- I published a new version by mistake: open the **Publication** tab and take the earlier version offline under the number of versions, on top, so that readers see one again. The email to followers can't be called back.
- There is no **A new version** in the **Publication** tab: only an article or a separate story that is online, and has newer edits, can get one.
- The check of a data file is paused: it failed 3 times in a row, and the reason is at the file, under **Data files** in the **Analysis** tab. When the file moved, add it again from its new address. Then press **Check now**.
- **Update** or **Replace with a newer file** says it is the same file: the file at the address hasn't changed since you fetched it.

## Accounts and mail

- I can't sign in: use your username, not your email address. For a forgotten password, press **Forgot your password?** on the sign-in page: you get a link by mail. No mail? Look in the spam folder. The link only goes to an address you confirmed, so if you never did that, mail support@mail.substance.page.
- After **Continue with GitHub** my documents are gone: you are in another account. Sign out, and sign in the way you did before.
- The mail to confirm my address doesn't come: look in the spam folder, then send it again in [Settings, Account](/settings#account).
- A story I mailed doesn't become a draft: see Writing by email.
- A reader says their comment doesn't show: the first one waits until they open the link we mailed them and press **Show my comment**. Ask them to look in the spam folder. Nobody can comment at all: see that comments are on in [Settings, Publishing, Comments](/settings#publishing/comments) and for that article, in the **Publication** tab of its document.
- I get no notifications about comments or replies: they are on for each device separately. Open [Settings, Account, Notifications](/settings#account/notifications) on that device, see that it says On, and press **Send a test**. If it says they are blocked, allow notifications for Substance in the browser's site settings. Also look at the notification settings of the phone or computer itself, and at Do Not Disturb or Focus. On an iPhone or iPad they only work from the Home Screen: see Replies from readers. A private window can't show them.

## Your own domain

- [Own domain](/settings#publishing/domain) keeps waiting for the TXT record: compare the name at your domain company with the one on the page. Many companies add your domain to the name by themselves, so that it is there twice: then leave it off the end. New records can take a few hours. **Check now** looks again.
- It keeps waiting until the domain leads to Substance: remove other A, AAAA or CNAME records with that name. If the domain is at Cloudflare, set the CNAME to "DNS only".
- "This domain stopped working": one of the two records is gone or changed. Put it back as the page shows it.

## AI and voice

- "That is a lot of questions", in the help chat: wait a few minutes. The **Chat** of a document goes on working.
- The **Chat** says it has no web search or outside service: only the **Analyst** has those. Press **Ask the Analyst** on its card, or give the document a computer first.
- A file that the AI downloaded isn't under **Data files**: ask it to add the file to the data files. It has to be CSV, TSV or Parquet.
- "You've used today's allowance for the analyst": it starts again at midnight UTC. Use the **Chat** meanwhile.
- "You've used this month's AI": the AI menu, the **Chat** and the analyst share one allowance for a month, and it is used up. The message says when it starts again. [Settings, Plan, Usage](/settings#plan/usage) shows how much is used. On the free plan the same place has a link to Pro, which has more. On Pro and Studio you can buy credits there and go on at once. Everything else goes on working.
- "Your document computers have used this month's hours": they start again on the day it names, and R still runs in the browser. On Pro and Studio they go on with credits: [Settings, Plan](/settings#plan).
- "Stripe, which takes the payments, didn't answer", after **Get Pro**, **Buy credits** or **Manage payment**: try again in a moment. Nothing was paid.
- "Stripe, which takes the payments, refused this", when you connect Stripe to charge your readers or when a reader pays: trying again won't help, because it needs a fix on our side. Tell us with **Get help**. Nothing was paid.
- Your country isn't in the list when you connect Stripe: Stripe can't make an account that takes payments there, so you can't charge readers from it.
- "Stripe's form didn't open, and nothing was paid": press **Back to the plans** and try again.
- You paid and the page still says the free plan, or doesn't show your credits: it changes when Stripe says the payment came, mostly within a minute. If it doesn't, [write to us](/support).
- **Undo** on a change of the chat doesn't work any more: the text was changed since. Use **History**.
- The microphone does nothing: allow it for the site in the address bar of your browser.
- An agent can't publish, delete or commit: allow that under [Permissions](/settings#ai/permissions).

Still stuck? [Write to us](/support).
