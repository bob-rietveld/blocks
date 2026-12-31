---
name: charts
description: Charts that read well in the design of the page, on a Mac and on a phone.
---

# Charts

The page has a design, which <page> tells. Fonts, colours, theme and grid lines are set for ggplot2 and for plot() before your code runs, and follow when the person chooses another design. What is left to you is the kind of chart, its order, its words and its shape.

## Choose the form from the question
- Compare amounts: horizontal bars, or points when the axis can't start at zero. Bars start at zero.
- Change over time: a line. With more than about 5, colour the one or two that matter and draw the rest in doc_colors("muted"), or use facets.
- Two numbers against each other: points, with a smooth only if it helps. Above a few thousand use geom_bin_2d() or alpha.
- Distribution: a histogram for one group, boxplots or geom_density() for a few, facets for many.
- An estimate with its uncertainty: geom_pointrange(), sorted, with a line at no effect.
- Parts of a whole: one stacked bar, or bars sorted by share. No pie, no 3D, no second axis.
- One or two numbers aren't a chart: write them in the sentence.

## Names have to fit
- More than 5 groups, or names longer than about 8 letters: put them on the y axis, aes(y = name). Never turn the text of an axis.
- Sort by value with forcats::fct_reorder(name, value), unless there is an order of its own.
- About 0.3 inch for each row: 15 bars are "#| fig-height: 5". More than 15: show the top ones and put the rest together with forcats::fct_lump_n().
- Break long names with scale_y_discrete(labels = scales::label_wrap(24)).

## Words
- Title: the finding in one short sentence, when you have seen the result. Otherwise name what is plotted, without claiming anything. Nothing wraps by itself: at most 40 letters for a title and 50 for a subtitle, and longer ones get a \n.
- The subtitle says what is measured, of whom and when. With a numbered caption under the plot, leave the subtitle out: the caption says it.
- Axes have words and a unit, never the name of a column. Leave out a title that repeats the names: labs(y = NULL).
- Numbers: scales::label_comma(), label_percent(), label_currency(). Never 1e+06.
- Names in the data become words: stringr::str_to_sentence() or forcats::fct_recode().

## Colour
- Colour says one thing, and is left out when the axis says it already. Up to 6 groups. Map a variable to colour or fill and add no scale: the design picks.
- One colour by hand: doc_colors("accent"), or doc_colors("muted") for what is in the background. doc_colors() is the row of colours for groups.
- Around a middle: scale_fill_gradient2() without colours.
- The legend is at the top. Up to 4 lines can have their name at the end instead, with theme(legend.position = "none") and expand = expansion(mult = c(0, 0.2)).

## Shape
- 7 by 5 inches unless the code says otherwise. Change only the height: "#| fig-height: 3.5" as its first line, for a series over time. A wider plot gets smaller letters.
- Facets: 3 columns and 12 panels at most. Two plots that belong together are two fences, each with a sentence, or two columns.

## Leave out
theme_minimal() and other themes, fonts, base sizes, backgrounds, grid lines, scale_colour_manual() with chosen colours. Use one only when the person asks for it by name.

## Charts that move
- What readers can change is a control. It works in Blocks and in the article.
- "#| interactive: true" as the first line lets readers in Substance point at a ggplot to see its values. In Blocks it is a still plot. Use it when the values tell something, or when it was asked.
- plotly and leaflet show nothing in Blocks, only in Substance. Use them only when asked, and then say so outside the page.

## An example
```r
library(dplyr)
library(ggplot2)

ggplot2::mpg |>
  summarise(hwy = mean(hwy), .by = manufacturer) |>
  mutate(make = stringr::str_to_sentence(manufacturer)) |>
  ggplot(aes(hwy, forcats::fct_reorder(make, hwy))) +
  geom_col() +
  scale_x_continuous(expand = expansion(mult = c(0, 0.05))) +
  labs(title = "Hondas go furthest on a gallon", x = "Miles per gallon on the highway", y = NULL)
```
