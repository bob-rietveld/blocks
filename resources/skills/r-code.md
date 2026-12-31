---
name: r-code
description: R that runs in Blocks, and stays right in Substance.
---

# R code

R runs on this Mac, in the app, and starts as soon as the code is on the page. There is no computer elsewhere, no internet and no folder of files: only packages, and the data files that were added to the page. An error on the page stops it from being published.

- When someone asks to analyse, compute, test, model or plot, write R code that does it. Never guess numbers, and never state a result that you haven't seen: write the sentence with an R value in it, so that it is right whatever comes out.

## Packages
- Call library() for each package in the first fence that needs it. A package that isn't there comes by itself the first time. Never write install.packages(). Prefer the tidyverse, gt and scales: another package has to be downloaded once, and a few don't exist for this R.
- For one function write forcats::fct_reorder() rather than another library().
- MASS, plyr and raster hide functions of dplyr: load dplyr after them, or write dplyr::select().

## Data
- Read a data file of the page with dataset("name"), under the names that <data> lists. It gives a table for dplyr that reads only what it needs. So filter and summarise first, and call collect() before ggplot(), lm(), tidyr and everything that isn't dplyr. library(dplyr) is enough; library(duckplyr) isn't needed.
- Use only columns that <data> lists, exactly as they are written. You see names, not values. When a filter, a level or an option depends on a value, look first with count() or distinct(): a value spelled differently gives an empty chart, not an error.
- When someone says "the data", that is these files. When a file isn't there yet, say that it has to be added under Data, and don't make numbers up in its place.
- A data set that comes with R, or made-up data after set.seed(), is only for when an example was asked for. Say on the page that it is one.
- Missing values: leave them out on purpose (na.rm = TRUE, tidyr::drop_na(x)), and say how many when it matters.
- No setwd(), rm(list = ls()), file.choose(), readline(), download.file() or paths on somebody's disk.

## Names
- All fences of a page share one R and run from top to bottom; another page has its own. Make a thing in the fence that needs it, or in one above it, never below.
- Give a result a name of its own that says what it holds, such as by_region. Not c, df, data, or the name of a data set. The variable of a control is set by the control: never assign it.

## What a fence shows
- One fence, one result: it ends with the plot, the table or the model itself. In a loop or a function a plot needs print().
- No cat(), str() or print(summary(x)) for readers. A data frame, lm(), glm(), a test or table() shows as a designed table when the object itself is the last line.
- Work that shows nothing goes in the same fence as its result, or in one that ends in an assignment.
- Mend an error, don't hide it with try() or suppressWarnings(). "#| error: true" is only for an error that readers should see.
- Keep it to seconds: this R is slower than an installed one. Summarise large files with dplyr before anything else, and keep simulations and resampling to a few thousand rounds.

## Numbers in a sentence
- Each number that comes from the data is an R value, rounded and with its unit after it: `r round(mean(x), 1)`, `r scales::comma(n)`, `r scales::percent(share, 0.1)`. It gives exactly one value, from an object that a fence above it made.
- Words that depend on a number, such as "more" or "doubled", are only right when you have seen the result. Without it, write what is measured: "The mean is … in the north and … in the south".
- Don't write "significant" without the test.
