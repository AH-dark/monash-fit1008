# Templates

## Reasoning

`Rectangle` defines `operator<` and `operator<=`, and both compare `width * height`, because area is the ordering the task asks for. `<` is what Subtask 1 needs and the only operator my Insertion Sort uses. Merge Sort needs `<=`: when two areas are equal it takes the left item, which keeps equal rectangles in the order they came in and makes the sort stable. That is also why both sorts return identical arrays. Each takes a `const Rectangle&`, so the right-hand rectangle is not copied and cannot be changed. `>` and `==` are left undefined because nothing needs them.

## Evidence of Testing

![](C1/screenshots/compile.png){width=100%}

![](C1/screenshots/generic-sorts-run-1.png){width=100%}

![](C1/screenshots/generic-sorts-run-2.png){width=100%}

![](C1/screenshots/generic-linked-lists-run-1.png){width=100%}

![](C1/screenshots/generic-linked-lists-run-2.png){width=100%}

![](C1/screenshots/sanitizers-and-leaks.png){width=100%}

## Word Count

The Reasoning section contains 98 words.
