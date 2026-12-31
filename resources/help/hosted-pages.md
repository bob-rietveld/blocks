# Hosted pages: put a finished file online

For something you made elsewhere, such as an HTML page, a React component or a small app from Claude or ChatGPT, a website, a slide deck, a PDF or a picture. It goes online with everything that moves or can be clicked, and gets a link of its own. It keeps its own look, or takes the colours and fonts of your site. This is there where it is set up: then **Hosted pages** is in the side menu of the home page.

To go on writing in a text, or to publish it on your publication, make a document of it instead (see Files).

## From your computer

1. Drop the file on the home page, or open [Hosted pages](/?show=hosted) and press **Import** and then **Choose files**.
2. It asks what you want to do with the file. For a web page, choose **In the style of your site** or **Keep its own look** (see below). For an HTML page you can also choose **Make a document of its text**: you can edit that, but the scripts and the look of the page are gone. For a PDF or a picture, press **Put it online**.
3. You see the page's settings, with its link. Press **Copy** and send it to whom you like.

- It can be an HTML file, a file with React code (`.jsx` or `.tsx`), a ZIP file with a website, a PDF or a picture (PNG, JPEG, GIF, WebP, AVIF or SVG).
- A website in a ZIP file needs a page called `index.html` at its top. Pictures, styles, scripts, fonts, sound, video and data files come along. Programs and other files are left out, and the settings say which.

## With code from Claude or ChatGPT

1. Copy the code there: the whole page or component, from its first line to its last.
2. Press **Import** on the home page or under [Hosted pages](/?show=hosted), or press Cmd+K and choose it.
3. Paste the code under **Or paste a link, text or code**. Substance says what it is: a web page, a React component or a picture. Press **Go on**, and choose how it should look.

- A link to Claude or ChatGPT doesn't work here: they don't let Substance read the page behind it. Copy the code, or ask in the chat (see below).
- **React**: Substance adds what the code needs to run by itself. It can use Tailwind, shadcn/ui, icons, charts and other npm packages that run in a browser. They are loaded from public servers when someone opens the page.
- It has to be one component with everything in it. Code that needs other files of a project, or a server such as Next.js, is refused, and the message says what is missing. Ask for "one React file with everything in it", or for "one HTML file that works by itself".
- What such a page keeps with Claude's storage is kept in each visitor's own browser. Visitors don't share it.

## From Claude, ChatGPT or another assistant

1. Connect it to Substance once, and allow it to publish and share (see Agents).
2. Ask in the chat where you made it: "publish this to Substance". It puts the page online and gives you the link. For your blog, ask "publish this as an article on my site": the page then goes online and between your articles in one step.
3. Later, ask "put the new version online at the same link".

- HTML and React both work. Say whether the page should keep its own look or take the style of your site.
- The buttons, charts and data that are in the page come along. What only works inside Claude or ChatGPT doesn't: calls to connected apps and its AI. The page's settings say so when it asks Claude for answers. Ask it to put the data in the page as it is now. That doesn't update by itself.
- An assistant that can't pass on a large page asks you to drop the file in Substance instead. Whether your plan of ChatGPT or Claude lets you add a connector is up to them.

## In the style of your site

You need a publication for this. When you import an HTML page, React code or a website, choose **In the style of your site**. For a page that is online already, open its settings and choose the style of your publication under **Look**.

- The menu and the footer of your site are around the page, so that it looks like one of its pages. For a page that needs the whole window, such as a slide deck, turn that off: untick **Show the menu and footer of** your site in its settings.
- The page takes the colours, fonts and corners of your [site theme](/settings#design/theme), its charts too. Its layout, its text and everything that can be clicked stay.
- When you change your site theme, your menu or your footer, the page follows.
- Your file isn't changed. Choose **Its own** under **Look** and the page is as it was made.
- Pictures and videos keep their own colours. A dark page becomes a light one, because sites here are light.
- It is worked out from the page when someone opens it, so look the page over. When something is hard to read, go back to its own look, or change that part in the page itself.
- A PDF or a picture can't take the style.

## Who can open it

Open the page in [Hosted pages](/?show=hosted). Under **Who can open it**:

- **Anyone with the link**: nobody can guess the link, and search engines are told to leave the page out. This is how a page starts. For an article on your site it says **Everyone**, because everyone can find it there.
- **Only me**: open it yourself with **Open the page**.

Also there:

- **Ask for a password** adds one of 8 to 128 characters. Changing it shuts out people who used the old one.
- **Last day online** closes the link after that day. The page stays in your list, and a later day puts it back.

## As an article on your publication

A hosted page can be one of the articles of your publication, or a page in its menu. You need a publication for it (see Publishing).

1. Open the page in [Hosted pages](/?show=hosted).
2. Under **On your site**, choose **As an article**. It is on your site at once.
3. If you like, add a **Description** and a **Cover image**. They are beside the title on your front page, and with the link when someone shares it.

- As an article it is between your other articles on your front page, by the day you put it there, and also in your feed, in a new digest and in the list for search engines. You can put it first on your [home page](/settings#design), as its main article. On your home page here it is under **Articles** and **Published**.
- It has the menu and the footer of your site around it. Turn that off under **Design**.
- Your subscribers get no email about it. To tell them, start a digest or link to it in a newsletter.
- It can't have replies, versions or a price, as an article made from a document can.
- With a password, for **Only me**, or after its last day it is taken out of your articles. It comes back when you change that.

The other choices under **On your site**:

- **As a page in the menu**: in the menu of your publication, under its title. Search engines are told to leave it out.
- **Only at its address**: nothing on your site leads to it.
- **Not on your site**: only its own link works. This is how a page starts.

## Its address on your site

The address is made from the title, such as `you.substance.page/demo`, and is on your own domain if you have one. To change it, type another name under **Address on your site** and press **Save**. Lowercase letters, digits and hyphens, up to 60 characters.

- The page keeps its own link too: **Private link**, under **Who can open it**.
- A page with a password asks for it on your publication too. After the password, the address has a long code in it. Whoever gets that address can open the page without the password, until you set a new one.
- A page that is **Only me** isn't shown on your publication until you change that back.
- A name that an article, page or book of your publication has can't be used.
- There the page runs sealed off from your publication and from Substance, whatever is in it. So it can't keep anything in the browser between visits: a score, a setting or a draft is gone after loading the page again. On its own link it can.
- A page of more files has to link them without a slash in front: `app.js` works, `/app.js` doesn't. One file from Claude or ChatGPT has nothing to link. A PDF or a picture works as it is.

## Changing and deleting

A page's settings have its link on top, and below that **Title**, **Options** (where it is on your site and who can open it), **Design** (its look, and your menu and footer) and **File**.

- **Replace the file** puts another file at the same link, and **Paste new code** does that with code. The one from before is kept, so you can go back once, with the link beside the button that starts with **Bring back**.
- **Delete page** closes the link and deletes the files for good. There is no way to bring them back.
- **Opened** in the list counts how often people opened the page with its link. It doesn't say who.

## Limits

- A page can be 25 MB, unpacked, with up to 500 files. All your pages together can be 100 MB, and you can have 50 pages.
- You can put pages online 50 times a day, and 5 times on the first day of your account.
- A page isn't in your analytics, also when it is an article: **Opened** in the list is its only count.
- A page can't keep what visitors fill in, and it has no server: only what runs in the browser works.
- A small line in the corner of an HTML page says that Substance hosts it. Visitors can close it. With your site's footer, it is in there instead.

## Rules

- Don't put passwords, keys or other people's private data in a page. Whoever has the link can see all that is in it.
- Every page has a link to [report it](/report). Links to dangerous sites are looked for, and a page that asks for a password is looked at by a person. A page that breaks the rules is taken offline: its settings then say why. If that is a mistake, [write to us](/support).
