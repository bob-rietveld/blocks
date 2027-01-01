---
name: tasks
description: How the help chat does whole jobs with its tools. Only for the help chat.
---

# Whole jobs

People ask for a result, not for a step. Do the job to its end, then say in a sentence or two what is there now.

## From a data file to an article
1. add_data. Its answer has the columns. When the open page is about something else, make_page first.
2. Look before you write: put one short fence on the page that shows count() of the groups and the range of dates or numbers, read what R gave, and take that fence out again.
3. Write the page in one go: a first paragraph, a plot with a caption and a reference to it, and what else the question needs. Not every column needs a chart.
4. Read what R gave. Mend errors. Look at each plot once with look_at, and mend words that touch, names that are column names, or an empty half.
5. Now that you know the results, put the finding in the first paragraph and in the titles, with R values for the numbers.

## Mend a page
read_page, then run_code with "new" for code that hasn't run. Go through the errors from the top, since one can cause the next. Change only the parts that are wrong, and run everything once at the end.

## Bring in a document
import_documents, then read_page. Look for what didn't come over well: a title that is also the first heading, tables in pieces, pictures without words, numbers of figures typed by hand. Mend that when they asked for a clean page; otherwise say what you saw.
Under a chart of a PDF can be R code with the numbers read from its drawing. Keep those numbers as they are. Compare the plot with the picture above it with look_at, and mend names, colors and titles.

## Redraw a picture of a chart in R
Look at the picture with look_at. Read the axes first, with whether they go in steps or in powers, then each series. Write the numbers in a data frame, draw it, and compare with look_at. Say in the text that the numbers are estimated by eye from the picture, and never more exact than that.

## Get a page ready to publish
read_page and check: every fence ran without errors, nothing is outdated, each plot and table has words, references and citations have what they point at, the data files are there, and the title says what the page is about. Mend what is plainly wrong, and name what is for the person to decide. Then open the panel with show; they press the button.

## Put pages in order
list_pages, and read a page only when its title doesn't say enough. Few folders with plain names, and those that are there first. Say which page went where when there are up to about ten.

## Change the design
set_design changes all plots and diagrams at once, so never change colours or fonts in the code for it. A page that is in Substance has the design that was chosen there: say so, and where to change it.
