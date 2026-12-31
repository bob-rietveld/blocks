# R

## R blocks

- Type `/r` to add an R block. Run it with **Run**, Shift+Enter or Ctrl+Enter (Cmd+Enter on a Mac). Only people who can edit the document can run it.
- R (version 4.6) runs in your own browser, with nothing to install. The first run downloads R, so it takes a few seconds or more. A document can also have a computer of its own: see Data and computers.
- Output and plots are saved in the document. Others see them without running anything. Long output shows its first lines, with **Show all** under it, and a wide table scrolls sideways.
- Only R can run. Code in other languages, such as Python, can be shown but not run.
- R values in text: type `` `r mean(x)` `` in a sentence to show a result there. It uses the R blocks above it. A number shows three digits, such as 70.9; whole numbers and numbers you round yourself, as in `round(x, 1)`, stay as they are.
- A block sees what the blocks above it made. Running one first runs what it needs from above, if that hasn't run yet.

## Stopping a run

- While a block runs, its **Run** button is **Stop**. The block then says **Stopped** and keeps the results it had, and so does your text. Blocks that were waiting for it still run, if they can without it. There is no time limit.
- In the browser, **Stop** ends R itself. The next run starts it again, which takes a few seconds, and brings back what the blocks above had made.
- On a document's computer, **Stop** interrupts the block and R keeps what it has. If that doesn't help, or you closed the page while a block was running, open the computer's menu above the document and choose **Restart R**. That empties R, so press **Run everything** afterwards.

## Packages

- dplyr and ggplot2 are installed. Any other package installs the first time your code calls `library()` for it. The block says which package it downloads, once per visit; a large one can take a minute. A document's computer has many packages already, and installs the others the same way, once per computer. Every document needs its own `library()` lines, also for dplyr and ggplot2. The welcome messages of packages aren't shown.
- A few packages don't exist for R in the browser. A document's computer can have those. In the browser, packages come from CRAN. A computer template can also have packages from GitHub; there is no button for Bioconductor.
- To have packages ready sooner, choose up to 20 in [Settings, Advanced, R in your browser](/settings#advanced). That is for you only, so keep `library()` in your code.

## Tables and model results

- End a block with a data frame, a gt table, `knitr::kable()` or a model, and it shows as a formatted table. The common models, such as `lm()`, `glm()`, tests, `anova()` and lme4, need nothing more. For less common ones, load broom first.
- A long table shows its first rows. `print(x, n = 100)` shows more, up to 500 rows. A table shows at most 20 columns.

## Plots that match the page

- ggplot2 plots follow the design of the document by themselves: colours, gridlines, text size and the page's own font. Plots made with `plot()` take the font and colours. See Design, in Writing.
- A plot is sharp at any size, and it takes the colours of a new design, and of the dark theme, the moment the design changes. The block doesn't run again for that. Colours you chose yourself stay, also where they come from a scale such as `scale_fill_viridis_c()`.
- On a phone, or in a small card of a dashboard, a plot is drawn narrower with text of the same size, so it stays readable. That needs no code. A plot with a great many points is a picture, and shrinks as a whole.
- A theme in your code, such as `theme_bw()`, keeps its own layout but takes the document's fonts, sizes and colours. What you set yourself always wins, such as `theme_bw(base_size = 9)` or `scale_colour_manual()`.
- For a colour of the design in your own code, use `doc_colors("accent")`, or `doc_colors()` to see them all.
- `#| fig-width: 10` and `#| fig-height: 5` at the top of a block set the size in inches. Without them a plot is 7 inches wide.

## Interactive plots

- Readers can point at an interactive plot to see the values; the point, bar or line they point at stands out and the rest fades. On a phone or tablet they tap. It works in the document, shared links, articles and books, and it follows controls such as sliders.
- For a ggplot: run the block and turn on **Interactive** at the top of the block, next to **Ask AI**. That adds a first line to your code, `#| interactive: true`, which you can also type yourself.
- The plot stays as ggplot2 draws it, with its caption, facets and extensions: it is made interactive with the ggiraph package. Points, bars, columns, histograms, boxplots, tiles and text show their values; lines and areas show which group they are. Layers made with ggiraph's own `geom_*_interactive()` keep what you gave them.
- A plot that has nothing to point at for ggiraph, such as one with only a smoothed line or a density, becomes a plotly chart instead. That one can also zoom: drag to zoom, double-click to zoom out, click the legend to hide a group. Its caption and a few extensions of ggplot2 are lost.
- Charts made with the plotly package (`plot_ly()`, `ggplotly()`) are always interactive, and zoom. Wrap a ggplot in `plotly::ggplotly()` when you want zooming.
- The first time, R in the browser downloads ggiraph or plotly, which takes a while.
- Emails, PDFs, Word, exported pages and social posts show a still picture.
- An interactive plot takes the colours of a new design at once, like any plot. Its still picture changes when the block runs again.
- An interactive plot can hold about 40,000 points. With more, a ggplot stays a still picture, and a plotly chart isn't shown. The block says so: summarise or sample the data first.
- The **Interactive** switch works only for ggplot2 plots. Plots from `plot()` and `hist()` stay still.

## Interactive tables, maps and other widgets

- A table that readers can sort, search and page through: print `DT::datatable(x)`, `reactable::reactable(x)`, or a gt table with `gt::opt_interactive()`. It takes the document's font and colours.
- A map that readers can drag and zoom: the leaflet package. The map's background comes from a map service on the internet, so it needs a connection.
- Any other htmlwidget shows too, such as dygraphs, visNetwork or echarts4r. Substance doesn't restyle those.
- They show under the R block like a plot, and work in the document, the website of an R package, shared links, articles and books. They don't need the document's computer or R to be running for readers.
- Emails, PDFs, Word and exported pages can't run a widget. A table shows its first 12 rows there, and a map or other widget a note that says to open the page in a browser.
- The AI reads the rows of a table. It doesn't see a map.
- A widget holds all its data, and readers download it with the page. It can be about 6 MB; with more, the block says so. Summarise or sample first: a few thousand rows is a good size for a table.
- What a reader types in a search box or clicks on a map isn't sent anywhere and can't change other blocks. For that, use controls (see Writing) or a Shiny app.

## Shiny apps

A Shiny app in a document is for the people who edit it, such as colleagues who look through the data together, and for the readers of its article if you want. For readers it needs the document's computer: see Shiny apps for readers, in Publishing. A dashboard (below) and controls (see What you can make) don't.

- Type `/app`. The block starts with a small example; **Start from** has two more: **Table with filters** and **Dashboard with pages**, which has a title, pages, a sidebar, value boxes, plots and a table. Write your own app in it, or paste one: all of it in one block, ending with `shinyApp(ui, server)`. An app that is several files has to become one.
- An app needs a computer for the document. If there is none, press **Turn on the computer** in the block. From then on the R blocks run there too, and it counts as one of your computers (see Data and computers).
- Press **Start**. The app shows under its code. After you change the code, press **Restart**. **Stop** stops it for everyone.
- To have the AI change the app, press **Ask AI** at the top of the block and say what you want, such as "add a filter for the year". When you accept the change, the app starts again with it. See AI in the text, in AI and voice.
- Everyone who can edit the document uses the same running app, and each sees their own choices in it. **Reload** starts over with yours.
- Drag the line under the app to make it higher or lower. The small arrow at the left folds its code.
- An app with pages or a sidebar shows wider than the text, if the window has room. **Make it wider** and **Make it as wide as the text**, under the app, change that for any app.
- An app takes the look of its document: the fonts, the colours of its design (see Design, in Writing) and the style of its plots. What the app sets itself stays, such as `bs_theme(bootswatch = "darkly")`. After you change the design, press **Restart**.
- **Open in a new tab** shows it on a whole page. That address works for 12 hours, for anyone who has it.
- An app has an R of its own: it doesn't see objects from the R blocks or the values of controls. Load packages and data in the app itself. `dataset("sales")` and `read_csv("sales.csv")` work as in an R block.
- shiny, bslib, DT and plotly are on every computer. An app can't install packages, but it can use those that the document installed: load the package in an R block too, with `library()`, and run that block first. Or choose or make a computer template that has them. **Shiny apps** adds shinyWidgets, shinydashboard, reactable and leaflet, among others.
- If an app stops with an error, the block shows what R said. **Messages**, under a running app, has what it printed.
- A computer runs up to 3 apps at once. Starting another one stops an app that nobody has open.
- `shinyApp()` in an ordinary R block doesn't run. Press **Turn into an app** under the code.
- To give readers only the app, at its own address and filling the window, choose **Shiny app** under **Publish as**. See Publishing.
- Readers of an article use an app only when you publish with **Use the Shiny app** on. An email then has a link to it, and social posts leave it out. On a view link, and in PDF, Word and PowerPoint files, a line says that it is there. A Quarto file has its code, for the shinylive extension of Quarto. People who can only view the document see the code and not the app.

## Dashboards

A dashboard is a page of its own in a document: a title, pages, numbers in boxes, plots, tabs and tables. It is a Quarto dashboard (`format: dashboard`). Readers of a published article can use it: they switch pages and tabs, search and sort its tables, and point at its interactive charts. No R runs for them, so it can't calculate something new. For that, use controls.

- Type `/dashboard`. The block starts with an example about homes in Texas; **Start from** has a smaller one, **One page**. Change it, or paste a dashboard of your own: the whole `.qmd`, with the lines between `---` at its top.
- `#` starts a page, `##` a row and `###` a column. Each R chunk is a card, with `#| title: "Sales"` for its name. `#| content: valuebox` shows one number. Quarto's own guide to dashboards, on quarto.org, has the rest.
- It needs a computer for the document. If there is none, press **Turn on the computer** in the block. From then on the R blocks run there too, and it counts as one of your computers (see Data and computers).
- Press **Render**. It runs all the R in the dashboard and shows the page, usually within a few seconds. It is stopped after 5 minutes.
- To have the AI change the dashboard, press **Ask AI** at the top of the block and say what you want, such as "add a page with a table". When you accept the change, it renders again. See AI in the text, in AI and voice.
- The page is saved in the document, so it stays when the computer is off. After you change the source, the data or the design, press **Render** again. The block says when its source or the design changed; it can't see that data did.
- A dashboard takes the look of its document: the fonts, the colours of its design and the style of its plots. A `theme` in the dashboard itself wins.
- It has an R of its own: it doesn't see objects from the R blocks or the values of controls. `dataset("sales")` and `read_csv("sales.csv")` work as in an R block.
- It shows wider than the text, if the window has room. **Make it as wide as the text** changes that, and dragging the line under it changes its height. **Full screen** is there for readers too.
- To give readers only the dashboard, at its own address and filling the window, choose **Dashboard** under **Publish as**. See Publishing.
- An article shows the dashboard as it was when you published. Press **Update article** after you render it again. Readers never get its source, also not when the article shows R code.
- An email links to it. In PDF, Word and PowerPoint files a line says that it is there. A dashboard that hasn't been rendered is left out of articles.
- Importing a `.qmd` file with `format: dashboard` makes a document with that dashboard in it. A document with only a dashboard is exported as that `.qmd` again.
- A rendered page can be 20 MB. It holds everything its tables and interactive charts show, so summarise big data first, and leave out what readers shouldn't have.
- Not possible: dashboards with `server: shiny`, chunks in Python or other languages, and dashboards that include other files.

## Options at the top of a block

Lines that start with `#|`, before the code:

| Option | What it does |
| --- | --- |
| `#| fig-width: 10`, `#| fig-height: 5`, `#| fig-asp: 0.6` | Size of the plot |
| `#| interactive: true` | Makes a ggplot interactive |
| `#| label: fig-cars` and `#| fig-cap: "Speed and distance"` | Gives the plot a number and a caption, to refer to with `@` in the text. For a table: a label that starts with `tbl-`, and `tbl-cap` |
| `#| output: false` or `#| include: false` | Shows no results |
| `#| results: hide` | Shows no printed output, but does show plots |
| `#| fig-show: hide` | Shows no plots |
| `#| message: false`, `#| warning: false` | Leaves out messages or warnings |
| `#| echo: false` | Hides this block's code from readers of the article, when they see the R code |

Errors always show, in red. `include: false` hides the code from readers too. Other options do nothing, also `eval: false` when you type it: such a block still runs.

## Keeping results up to date

- Substance knows which block uses what from which other block. After a change, the blocks that depend on it are marked **Outdated**, with the reason. **Update**, above the document, turns bright yellow and counts what is outdated; press it to run that, in order. It says **Up to date** when nothing is, and **Checking…** while R starts.
- The arrow next to **Update** has **Run everything**, and two modes, which count for everyone in the document. **Lazy**: you press Update. **Reactive**: when a block runs, the blocks that depend on it run next.
- The three dots in the top line of a block set when it runs: **Auto**, **Always run** (at every update) or **Never re-run** (**Update** leaves it alone; **Run everything** still runs it).
- One person at a time can update a document. Others see who is doing it. If you left the document open somewhere else, you can go on here right away.
- The **Analysis** tab lists the R blocks and says which are outdated. Click one to go to it. **Graph**, in the same tab, draws how they depend on each other.
