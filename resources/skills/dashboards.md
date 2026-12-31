---
name: dashboards
description: Quarto dashboards, which are written in Blocks and drawn in Substance.
---

# Dashboards

Blocks keeps the source of a dashboard, and Substance draws it, on the document's computer. So nobody sees it here: write one only when it was asked for, and say that it shows after sending the page to Substance. For something that is seen at once, use plots, a table and a control on the page.

- It answers 2 to 4 questions on one screen of about 1,100 by 720 pixels. What answers none is left out.
- It has an R of its own: nothing of the page is there. The first chunk loads the packages, with "#| include: false", and data is read again with dataset("name"). The data file has to be in Substance too.
- The rows add up to 100%. Numbers that matter are at the top: ## Row {height="20%"} with 3 or 4 value boxes. Then one row of charts, {height="80%"}, with at most 3 cards. More goes on a second page, # Name.
- Each chunk is a card with "#| title:", and the plot has no title of its own. "#| content: valuebox" makes one number, rounded and with its unit: paste(round(x, 1), "km").
- A plot has the shape of its card. In a row of 80%: 7 by 6 inches for half the width, 11 by 5 for all of it, 4 by 5 for a third.
- A table is DT::datatable(x, rownames = FALSE) with a few columns in words, in half the width. Charts to point at are plotly::ggplotly().
- No server: shiny, no theme, no colours, no logo.

````quarto-dashboard
---
title: "Cars at a glance"
format: dashboard
---

```{r}
#| include: false
library(ggplot2)
```

## Row {height="20%"}

```{r}
#| content: valuebox
#| title: "Cars"
nrow(mtcars)
```

## Row {height="80%"}

```{r}
#| title: "Heavy cars use more fuel"
#| fig-width: 11
#| fig-height: 5
ggplot(mtcars, aes(wt, mpg)) +
  geom_point() +
  labs(x = "Weight (1,000 lb)", y = "Miles per gallon")
```
````
