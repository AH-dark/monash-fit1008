# Complex Complexities

`l`, `c` and `s` are the numbers of likes, comments and shares. One operation is one username comparison; the counters around it are constant work. Worst case means no username is in two lists, so no search stops early.

## Operations and Complexity

| Function | Operations | Big-O |
| --- | --- | --- |
| `bubble_sort` on `likes` | Inner loop runs `l-1`, `l-2`, down to `1` times: `l(l-1)/2` comparisons, up to 3 assignments each. | `O(l^2)` |
| `linear_search` | Worst: one comparison per element when the name is absent. Best: the name is first, one comparison. | Worst `O(c)` on comments, `O(s)` on shares; best `O(1)` |
| `binary_search` | Worst: the range halves each loop, at most `log2(l) + 1` iterations of 2 comparisons. Best: the first midpoint matches, one comparison. | Worst `O(log l)`, best `O(1)` |
| `user_score` | At most 7 boolean tests and 4 additions, any input. | `O(1)` |
| `count_liked` | `l` iterations, each scanning every comment and share: `l(c + s)`. | `O(lc + ls)` |
| `count_comment_no_like` | `c` iterations of a binary search plus a share scan: `c(2 log2(l) + s)`. | `O(c log l + cs)` |
| `count_only_share` | `s` iterations of a binary search plus a comment scan: `s(2 log2(l) + c)`. | `O(s log l + cs)` |

### Function `engagement_score`

Operations are the sum of its four calls:

`l(l-1)/2 + lc + ls + 2cs + 2(c + s)(log2(l) + 1)`

The Big-O complexity is `O(l^2 + lc + ls + cs)`: `log2(l)` is smaller than `l`, so both logarithmic terms are covered by `lc` and `ls`. Sorting is the only quadratic term, and it is quadratic in `l` alone. Best cases cannot rescue it: `bubble_sort` has no early exit, so the total stays quadratic.

Execution time was measured with `l = c = s = n`, one size per run, timed by the shell's `time`: 1000, 2000, 4000, 8000 and 16000 took 0.051, 0.186, 0.718, 2.857 and 11.463 seconds, so each doubling of `n` costs about 4x.

## Evidence of Measurement

![Building the inputs](P4/screenshots/input-construction.png)

![Measuring the time](P4/screenshots/timing-harness.png)

![Compiling and running](P4/screenshots/compile-and-run.png){width=88%}

## Charts

![Time, operations, Big-O](P4/chart.svg){width=70%}

Drawn by `P4/plot_chart.py` (matplotlib). The series use different units, so each is divided by its value at `n = 16000`.

## Conclusion

The three lines coincide: measured time grows exactly as the operation count and `O(n^2)` predict. Dividing each time by its predicted operation count gives 11.2, 10.3, 10.0, 9.9 and 9.9 nanoseconds, so one operation costs constant time. The smallest runs sit above that line because `time` also counts start-up and `O(n)` array filling, invisible at 11 seconds but not at 51 ms. All five runs use `l = c = s`, so they cannot separate `l^2` from `cs`; that needs one list far longer.

Sorting `likes` is the wrong choice. Whichever array is sorted, cross-checking still costs `O(lc + ls + cs)`, because only lookups into the sorted array become logarithmic. The single Big-O difference is the sort itself: `l^2`, `c^2` or `s^2`. So the best array to sort is the smallest. Sorting `shares` doubles the `lc` scanning, a constant, while `l^2` is a whole order of growth. In practice likes are the cheapest action and shares the rarest, so `shares` is normally smallest and `likes` the worst pick; a post shared more than liked flips that.

## Word Count

This document contains 499 words.
