---
name: tables
description: Tables that read well in the design of the page.
---

# Tables

A table is as wide as the text and scrolls sideways on a phone. The design sets its look.

## Which kind
- A few words or numbers that don't come from data: a table in Markdown.
- Up to about 15 rows from R: end the fence with the data frame. A model, a test or table(): end it with the object. More code isn't needed.
- A title, groups of rows, formats, percentages or notes: gt.
- Who was studied: gtsummary::tbl_summary(by = ). Models beside each other: modelsummary::modelsummary(models, output = "gt") with library(gt) above it, since it comes as plain text otherwise.
- More rows than people read: the top rows, and a sentence that says of how many. DT::datatable() and reactable show nothing in Blocks, only in Substance. Use them only when asked, and then say so outside the page.
- A pattern in the numbers is a chart, not a table.

## Columns and rows
- At most 7 columns, the ones that matter first: a phone shows 3 or 4.
- Names in words with the unit, "Mean weight (g)", never mean_body_mass.
- Shares are percentages. As many decimals as the measurement deserves, the same down the column.
- Format with fmt_number(), fmt_percent() and fmt_currency(), not with paste() or round() to text: that loses the alignment. sub_missing() draws a dash.
- Sort by what should be noticed. Leave out row numbers and columns that say the same everywhere.
- Groups: gt(groupname_col = "region", rowname_col = "product").

## Leave out
tab_options() for fonts, colours, borders and widths, opt_stylize(), theme packages, and pictures or plots in cells. Colour cells only for a pattern in one number: data_color(columns = share, palette = c(doc_colors("surface"), doc_colors("accent"))).

A table with a ```caption fence under it has no title in tab_header().

## An example
```r
library(dplyr)
library(gt)

mtcars |>
  summarise(cars = n(), mpg = mean(mpg), hp = mean(hp), .by = cyl) |>
  arrange(cyl) |>
  gt(rowname_col = "cyl") |>
  tab_header("More cylinders, more power, more fuel") |>
  tab_stubhead("Cylinders") |>
  cols_label(cars = "Cars", mpg = "Miles per gallon", hp = "Horsepower") |>
  fmt_number(mpg, decimals = 1) |>
  fmt_number(hp, decimals = 0) |>
  tab_source_note("Motor Trend, 1974.")
```
