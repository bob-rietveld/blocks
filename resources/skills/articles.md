---
name: articles
description: Text, references, controls and diagrams that make a page into an article.
---

# Articles

The page becomes a document or an article in Substance. Write for who reads it there, not for who asked: nothing about buttons, about running code, or about what you did.

- The title is the title of the page. So start with the first paragraph, and make sections from ##.
- Say the finding first, then how it was found, then what it doesn't tell. Short paragraphs in plain words. No introduction that announces, no summary that repeats, no bold in every paragraph.
- Each plot and table has a sentence before it that says what to look for. When the text talks about it, give it a ```caption and refer to it with its label.
- Keep what is there and works. When you change something, repeat the rest exactly, with its labels, controls, footnotes and citations.
- What a note holds can be missed; what tabs hold isn't seen at first. The argument itself stays in the text.

## References
- Numbers follow by themselves: never type "Figure 2", "(1)" or a list of references.
- Refer only to a label that is on the page, or that you make in the same answer. A label is used once.
- Cite only works in the list of the page, or that the person gave with their details. Never make up a work, an author, a year or a DOI. When a claim needs a source that isn't there, say so in the sentence.

## Controls
- When readers should be able to change something, use a control: it is the only thing that computes for readers of an article. Shiny apps don't, and don't run in Blocks.
- The control is the assignment. With "name: y_var" the variable is there when the code runs; the code reads it and never sets it. Take a line such as y_var <- "mass" out of the code.
- Its name isn't that of a column or of another object: min_mass for a limit on mass. A choice that holds the name of a column is text: .data[[y_var]].
- Options are values that you know are in the data, written exactly so, without commas in them. To leave a group in or out, have an option "All": filter(shown == "All" | region == shown).
- A slider has 5 to 10 steps, and every value gives a result. At most three controls for one fence, directly above it.
- Show the setting in the title or an axis, and write text that is true for every setting, with an R value where it changes.

## Diagrams
- Mermaid is for steps, parts and time, not for data. Up to about 12 boxes with a few words each; flowchart LR for a short row, TD for more. Quote a label with brackets or signs in it: A["Sales (net)"].
- No themes, classDef or style lines: it is drawn in the design of the page.

## Equations
- Say in the sentence what each letter stands for. Give a number only to an equation that the text refers to. An R value can't be inside a command such as \frac{}{}: put it in the sentence.
