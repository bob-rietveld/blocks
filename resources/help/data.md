# Data files and computers

## Data files

- Open **Data files** in the **Analysis** tab and press **Add a file**, or drop one there: CSV, TSV or Parquet, up to 2 GB each and 30 for a document. **Import** on the home page starts a new document from a data file, its web address or a table you paste, with the block that reads it.
- **From a web address** takes a file that is online: paste the address of a CSV, TSV or Parquet file and press **Fetch**. The file is fetched once and kept like one you add yourself, so it doesn't change by itself when the file online does: see New data below. Use the address of the file itself, not of the page about it; a file's page on GitHub works. A file that needs you to sign in can't be fetched: download it and add it. Everyone who can edit the document sees the address, and can fetch their own copy from it.
- **Insert R block** adds the code that reads it: `dataset("sales")`. Use dplyr on it, such as `filter()` and `summarise()`. For an ordinary data frame, which is a table in R's own memory, end with `collect()`, as in `dataset("sales") |> collect()`: that loads the rows into R, which `lm()` and `ggplot()` need. `read_csv("sales.csv")` works too, once the file is there.
- Click the name of a data file to change it. Your code isn't changed with it. **Preview** shows the first 100 rows.
- **Replace with a newer file** puts another file in its place. The name stays, so your code keeps working.
- Data on the web or in a database: R in the browser can't connect to a database, and R in the browser often can't read a file from a website either. Add a file that is online with **From a web address**, or download the data and add it as a file. A document's computer runs ordinary R with internet. Don't type a password in your code, because everyone who may open the document can read it.
- With a computer, the AI can fetch data for you: ask the **Chat** or the **Analyst** to download a dataset and add it to the data files. It saves the data as CSV or Parquet on the computer, and the file is then in the list like one you added. The file is only on the computer, so on your device you don't have a copy.
- Blocks, the editor for the Mac, has the same list of data files. A file you add, rename, replace or take away there changes here too, and the other way round. The file itself stays where you added it: choose your copy once in Blocks, under **Data**. It fetches a file that you added from a web address by itself.
- Excel files can't be a data file. Save the sheet as CSV first. **Import**, on the home page, does make a document with a table of an Excel file.

## New data

A data file that you fetched **From a web address** can be checked for newer data, for as long as the source keeps its file at the same address.

1. Open **Data files** in the **Analysis** tab and choose **Every day**, **Every week** or **Every month** beside **Check for new data**. It looks once right away, to see that it works.
2. When the file at the address is another one, you get an email and, where you turned those on, a notification on your devices. It says how many rows there are now, and warns you when a column is gone, when there are no rows, or when there are less than half the rows there were.
3. Open the document from that message and press **Update** at the file. Your browser fetches the new file.
4. The R blocks that read it are outdated then. Run them with **Update** above the document, read your text again, and publish a new version (see New versions of an article, in Publishing).

- Nothing in your document or online changes by itself. You decide whether the new data goes in.
- **Check now** looks at once. **Never** turns the check off.
- After 3 checks in a row that failed, the check pauses and you get a message with the reason. **Check now** or another choice starts it again.
- Files up to 200 MB are checked, and you can have 20 files checked, in all your documents together. A file from your own computer has no address to check: use **Replace with a newer file**.
- The one who turns the check on gets the messages. Guests can't turn it on.
- To check, Substance fetches the file, compares it and keeps no copy: only its fingerprint, and what is new about its rows and columns.

## Where your data is

- The file itself stays in your browser and is not uploaded, unless the document has a computer. A file from a web address is the same: when the website doesn't let your browser fetch it, Substance fetches it for your browser and keeps no copy. Substance stores its name, size, columns and number of rows.
- What your code makes is uploaded. When an R block gives something a name, such as `sales <- dataset("sales") |> collect()`, Substance keeps a copy of that object, so that other editors and your other devices can go on without running the code again. A table that you load whole and give a name is then stored whole, with all its rows. Only people who can edit the document can get these copies, never readers. Objects over 50 MB, compressed, aren't kept.
- To keep the rows of secret or personal data out of Substance, don't give the loaded table a name. Filter and summarise first, and call `collect()` on the small result. A table from `dataset()` without `collect()` isn't stored, but a model or a plot that you give a name can hold the data it was made with.
- A copy that no block makes any more is deleted within about a day after you ran the changed block, and all of them go when you delete the document.
- Printed results and plots are saved in the document, so anyone who can read it sees them.
- So on another device, or for someone else who can edit, the file says **Not on this device**. The saved results still show. To run the code there, add your own copy of the file, or press **Fetch it from** when the file came from a web address. With a computer nobody has to: the file is on the computer.
- Readers of an article never get your data file, unless you send the document from R with its data (see Files). They do get the numbers behind an interactive plot, and all the rows of an interactive table or map.
- Clearing the data of your browser takes the files away. Keep the originals.
- The AI is given the names and columns of data files, not the files. It does see what R prints, so when it prints rows to have a look, it sees those rows. The analyst works with the files on the computer. See What the AI sees.
- A document sent from R with its data also has **Files readers get**: everyone who can read the article can download those. **Remove for readers** takes one away.

## A computer for a document

A computer runs R on a server in Frankfurt instead of in your browser. Everyone who can edit the document then works with the same data and objects, on every device, and more packages work. Choose it for heavy work, for packages the browser doesn't have, for Shiny apps, for Word and PowerPoint files, and for the analyst.

- Editors press **R in this browser**, above the document, and choose what a computer starts with. That starts it, which takes less than half a minute. Data files of the document are copied to it.
- It can start with **Tidyverse**, **Machine learning** (tidymodels, xgboost, random forests), **Maps and spatial data** (sf, terra, tmap), **Shiny apps** (shinyWidgets, reactable, leaflet), or a template of your own. You can add another set later; nothing is taken away.
- Computers come with Pro, which has 50 hours a month, and with Studio, which has 150. The free plan has none. The hours are for all your documents together, and as many documents as you like can have a computer: 1 for 50 hours or 50 for an hour each comes to the same. When the hours are used up, computers go on with credits if you have them (see Plans and paying), and are turned off if you don't. An account from before there were plans can have 2 computers until the day that [Settings, Plan](/settings#plan) names, without a limit on hours.
- So that no one account takes all of them, an account can have 25 computers at the same time. One that is turned off counts until it is deleted, and so does the computer of a document in [Recently deleted](/?show=deleted): choose **Delete for good** there to make room. When all computers of Substance are in use, R still runs in the browser: try again later.
- It sleeps about 3 minutes after the last editor closed the document, or after about 10 minutes in which nobody used R while the document stayed open. Time asleep doesn't count for your computer hours. It wakes in a few seconds when someone who can edit opens the document or runs R, and R still has all its data and objects. A Shiny app that someone has open keeps it awake, until nobody has touched the app for half an hour. Readers who move controls that the computer works out wake it too, and so do readers who use a Shiny app in an article (see Publishing). It then sleeps about 3 minutes after the last one is gone.
- A block that is running goes on when you close the page. **Update** and **Run everything** go block by block from your page, so keep that open until they are done.
- To see which documents have a computer, look at the **Computer** column of [your documents](/), a folder or a book. It is there once one of them has a computer. It can't show whether a computer is asleep.
- **Restart R** starts with an empty R. Press **Run everything** afterwards.
- **In this browser**, in the same menu, turns the computer off and brings R back to the browser, where you need your own copy of each data file. Turn it on again within 30 days and it is as you left it. After that it is deleted, with what was only on it. The document and its saved results stay.

## Computer templates

- Make one in [Settings, Advanced, Computer templates](/settings#advanced/templates): press **New template**, or add packages to one that is there. A template has up to 30 packages, and you can have 10 templates. The page also lists the packages every computer has.
- A package comes from CRAN when you write its name, such as `brms`. For one on GitHub, write `owner/repo`, such as `rstudio/gt`, or paste the address of its page. `owner/repo@v1.2.0` takes one version, branch or commit, and `owner/repo/folder` a package in a folder of the repository. The repository has to be public. A package from GitHub is installed after the others, so it can replace the CRAN version with a newer one.
- A package from GitHub is installed once, as it is at that moment. To get a newer version, name the version with `@`, or make a new template.
- After you save a template, Substance prepares it once, which takes a few minutes. When it says **Ready to go**, new computers start with everything installed. A computer you start before that installs the packages in the background.
- Only you can choose your templates, but everyone who edits the document uses the computer.
