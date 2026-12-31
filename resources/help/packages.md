# The website of an R package

An R package can have its website on your publication: a page for each function with the results of its examples, the articles, the README and the changelog. Substance makes it from the package on GitHub or on CRAN, or you send it from R. You need a publication for it (see Publishing).

## Converted or hosted

- **Converted**: Substance makes the pages. They have the colours, fonts, menu and footer of your publication, and the logo of the package. Readers can change the examples and run them in their own browser. You don't need pkgdown for this. Most packages are best off with this one.
- **Hosted**: the website that pkgdown builds goes online, with its own layout and extensions, in the colours and fonts of your site and with your menu and footer around it. Choose it when you put work into a design of your own.

You can send both, and switch between them later. The address stays the same.

## Make one from GitHub

For your own package. You don't need a workflow, a key or R.

1. Open [Settings, Publishing, R packages](/settings#publishing/packages) and choose **New package site**.
2. Choose **From GitHub**. The first time, choose **Connect GitHub**, and choose which repositories Substance can use.
3. Pick the repository and the branch. Substance shows which package it found there. When there are more in it, choose one.
4. Choose **Make the website**.

- It takes some minutes: the package is installed and its examples run on a computer of Substance, which is deleted after it. It doesn't use your computer hours.
- The website is public as soon as it is ready, also when the repository is private.
- It is made again after each push to that branch, and after a new tag or release with a newer version.
- **Make it again now** does it at once. **Stop updating from GitHub** leaves the website as it is.
- When a version doesn't work, the website stays as it was. The settings say what went wrong, with **Try again**.
- When you had a converted website of the package already, this one takes its place at the same address.

## Make one from CRAN

For any package on CRAN, by its name.

1. Choose **New package site** in [Settings, Publishing, R packages](/settings#publishing/packages), and then **From CRAN**.
2. Type the name as R writes it, with its capitals, and choose **Make the website**.

- Such a website shows the names of the authors and leads to CRAN. It also says **Unofficial**, because anyone can make one, and search engines are asked to leave it out.
- Is the package yours? Make the website from its repository, with **From GitHub**, also when you have one from CRAN already. It isn't marked as unofficial when the version on CRAN has that repository in the field URL or BugReports of its DESCRIPTION, or when the package isn't on CRAN.

## Send one from R

For a package that is only on your computer, or for the website that pkgdown builds. Allow publishing first: see Permissions, on the page about agents.

1. Install substancer in R: `pak::pak("bob-rietveld/substancer")`.
2. In the folder of the package, run `substancer::send_package()`. For the pkgdown website, run `substancer::send_package(how = "hosted")`.
3. The first time, your browser opens and asks for permission. After that you get the address, such as `you.substance.page/mypackage`.

Run it again to update the website. It remembers whether you chose converted or hosted, in the file `_substance.yml` in the package.

A GitHub workflow can do this too, which you need for a hosted website:

1. Run `substancer::use_package_action()` in the folder of the package. It adds a workflow for GitHub Actions.
2. Make a key under [Settings, Advanced, Keys](/settings#advanced/keys), and allow agents to publish under [Permissions](/settings#ai/permissions).
3. On GitHub, add the key to the repository as a secret with the name `SUBSTANCE_API_KEY`. The function shows where.
4. Commit the new files and push.

From then on the website is updated after each push to the main branch and after each release. Pull requests don't change it.

## Update it from CRAN

Substance looks at CRAN every day, and updates a converted website when a new version of the package is there.

- This is on by itself for a converted website of a package that is on CRAN, unless it comes from GitHub.
- To turn it on or off, choose **Update it when CRAN has a new version** in [Settings, Publishing, R packages](/settings#publishing/packages).
- **Look at CRAN now** looks at once. An update takes some minutes: the package is installed and its examples run on a computer of Substance, which is deleted after it. It doesn't use your computer hours.
- When a version doesn't work, the website stays as it was. The settings say what went wrong, with **Try again**. Substance tries by itself up to 3 times, a day apart.
- CRAN has only what its maintainer sent there: articles and pictures that were left out of the package aren't on the website after an update from CRAN. The groups of functions stay as in the last version that you sent from R or that came from GitHub.
- It changes the released version. The one in development under `/dev` stays until you send another.
- A hosted website can't be updated from CRAN.

## Released and in development

- A version such as 1.2.0 is a release, and is at the address of the package. A version with a fourth part, such as 1.2.0.9000, is in development, and is under `/dev`. A line on top says so, with a link to the release.
- Until you send a release, the version in development is at the address of the package.
- A hosted website has one version: the last one you sent.

## What is on a converted website

- The home page has the name, the logo, how to install the package, and the README.
- The page of a function starts with what it does and the first example with its result. How to call it, the arguments, the details and the other examples follow. An argument under **Usage** leads to what it does.
- All functions are in a menu beside the page. **Search** opens with Ctrl+K or `/`, and looks in all text.
- With **Run**, readers run an example in their browser, after a change if they like. The first time takes several seconds, because R and the package are loaded. A package with compiled code runs only when it is on CRAN, in the version that the browser gets from there.
- **Copy page as Markdown** copies a page for an AI assistant. The whole package is at the address with `/llms.txt` after it.

What it takes from the package:

- The groups of functions and articles come from `_pkgdown.yml` if there is one, and else from `@family`.
- The logo is `man/figures/logo.svg` or `logo.png`.
- Vignettes in Quarto and R Markdown become articles. Those in Sweave are left out.
- Interactive tables, maps and charts in examples and articles work for readers, as in a document: DT, reactable, leaflet, plotly and any other htmlwidget. One can be about 6 MB. A site that was made before December 30, 2026 has them after its next update.
- Other HTML that R code makes, such as a text with tags from htmltools, is left out.
- Examples in `\dontrun{}` are shown without a result.

## Change or delete one

Open [Settings, Publishing, R packages](/settings#publishing/packages).

- Choose **Converted** or **Hosted**. Readers see the change after about a minute.
- **Readers can open it** takes the website offline and back.
- **In the menu of your publication** puts the package in your menu, under its name. When two or more packages are in the menu, they are together under one title, **Packages**, which opens a list of them.
- To change that title, use **Title in the menu** at the top of the R packages settings, up to 30 characters. It is there once two packages are in the menu. Leave it empty to go back to Packages.
- **Address** is what comes after the address of your publication. Links to the old address stop working.
- **Delete** removes the website and everything that was sent for it, for good. The package stays as it is.
- To change the text, change it in the package and send it again. The look follows your [site theme](/settings#design/theme).

## Limits

- You can have the websites of 50 packages. A converted website can have 1,000 pages and be 200 MB.
- A hosted website counts as a hosted page: it can be 25 MB and 500 files (see Hosted pages). A large package fits better as a converted one.
- You can send packages 100 times a day, and look at CRAN yourself 20 times a day. A new website from CRAN counts as a look.
- Substance makes your packages from GitHub up to 30 times a day. After that it looks again the next day.
- A website isn't in your analytics, and your subscribers get no email about it.
