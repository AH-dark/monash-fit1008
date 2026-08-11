# Complex Complexities

`l`, `c` and `s` are the numbers of likes, comments and shares. One operation is one username comparison; surrounding counters and additions are constant work. Worst case means no username appears in two lists, so no search stops early.

## Operations and Complexity

| Function | Operations | Big-O |
| --- | --- | --- |
| `bubble_sort` on `likes` | Inner loop runs `l-1`, `l-2`, down to `1` times: `l(l-1)/2` comparisons, up to 3 assignments each. | `O(l^2)` |
| `linear_search` | One comparison per element, so all `n` when the name is absent. | `O(c)` on comments, `O(s)` on shares |
| `binary_search` | The range halves each loop: at most `log2(l) + 1` iterations of 2 comparisons. | `O(log l)` |
| `user_score` | At most 7 boolean tests and 4 additions, whatever the input. | `O(1)` |
| `count_liked` | `l` iterations, each scanning every comment and share: `l(c + s)`. | `O(lc + ls)` |
| `count_comment_no_like` | `c` iterations of a binary search plus a share scan: `c(2 log2(l) + s)`. | `O(c log l + cs)` |
| `count_only_share` | `s` iterations of a binary search plus a comment scan: `s(2 log2(l) + c)`. | `O(s log l + cs)` |

### Function `engagement_score`

Number of operations is the sum of its four calls:

`l(l-1)/2 + lc + ls + 2cs + 2(c + s)(log2(l) + 1)`

The Big-O complexity is `O(l^2 + lc + ls + cs)`: `log2(l)` is smaller than `l`, so both logarithmic terms are already covered by `lc` and `ls`. Sorting is the only quadratic term, and it is quadratic in `l` alone.

Execution time was measured with `l = c = s = n` for `n` of 1000, 2000, 4000, 8000 and 16000, and the results were 48.3, 179.0, 711.9, 2857.7 and 11448.8 ms. Every doubling of `n` multiplied the time by about 4.

## Evidence of Measurement

![Building the inputs](P4/screenshots/input-construction.png)

![Measuring the time](P4/screenshots/timing-harness.png)

![Compiling and running](P4/screenshots/compile-and-run.png)

## Charts

![Time, operations and Big-O](P4/chart.svg){width=80%}

The three series use different units, so each is divided by its own value at `n = 16000`.

## Conclusion

The three lines sit on top of each other, so the measured time grows exactly as the operation count and `O(n^2)` predict. The last column of the run divides time by predicted operations: 10.64, 9.90, 9.86, 9.91 and 9.93 nanoseconds, so one operation costs constant time. Only the smallest input sits above that line, because at 48 ms array allocation is still visible. Five doubling points are enough to show quadratic growth, but all use `l = c = s`, so they cannot separate `l^2` from `cs`; that needs runs where one list is far longer.

Sorting `likes` is the wrong choice. Whichever array is sorted, the cross-checking still costs `O(lc + ls + cs)`, because only lookups into the sorted array become logarithmic. The single Big-O difference is the sort itself: `l^2`, `c^2` or `s^2`. So the best array to sort is the smallest one. Sorting `shares` doubles the `lc` scanning, but that is only a constant, while `l^2` is a whole extra order of growth. This depends on real usage: likes are the cheapest action and shares the rarest, so `shares` is normally smallest and `likes` the worst pick. If a post were shared more than liked, that flips.

## Word Count

This document contains 491 words.
