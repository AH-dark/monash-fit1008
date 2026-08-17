# Custom Merge Sort

## Reasoning

`merge_sort` follows the three steps in the brief. It asks how many servers are free, caps `k` at `n`, and returns a copy when `n <= 1`. Otherwise it cuts the array into `k` pieces: each gets `n / k` items and the first `n % k` pieces get one extra, so no two pieces differ by more than one item, well inside the allowed `n / k` gap. Each piece is sorted by the same function, and the sorted pieces are merged.

The interesting part is merging `k` sorted lists. Scanning all `k` fronts for the smallest item costs `k` comparisons per item, so a large `k` would be punished. Instead `merge_sorted_lists` works in rounds: pair the lists up, merge each pair with an ordinary two-way merge, then repeat on the results. The list count halves every round, so `log2(k)` rounds are enough and one round touches each item once. A flag array records which lists this function created, so only those are deleted; the caller's arrays are left alone.

## Evidence of Testing

![](P6/screenshots/compile.png){width=100%}

![](P6/screenshots/edge-cases.png){width=100%}

![](P6/screenshots/verified-against-sort.png){width=100%}

![](P6/screenshots/sanitizers-and-leaks.png){width=100%}

## Time Complexity Analysis

`n` is the number of items and `k` the server count returned at that call.

**Merging.** A two-way merge of `a + b` items writes each item exactly once, so it costs `O(a + b)`. A round merges disjoint pairs, so one round over `m` items costs `O(m)`, and the number of lists falls `k, k/2, k/4, ...`, which takes `log2(k)` rounds. So `merge_sorted_lists` costs `O(m log k)`.

**Splitting.** Copying the items into `k` pieces is `O(n)`, and each piece holds `n / k` items give or take one.

That gives `T(n) = k T(n/k) + c n log2(k)`, with the `O(n)` split absorbed into the merge term.

**Solving.** Substituting the guess `T(m) <= c m log2(m) + c m`:

```
T(n) <= k [ c (n/k) log2(n/k) + c (n/k) ] + c n log2(k)
      = c n log2(n) - c n log2(k) + c n + c n log2(k)
      = c n log2(n) + c n
```

`k` cancels out: what the merge pays for `k` lists is exactly what the smaller subproblems save, so `T(n) = O(n log n)` whatever the servers report. Intuitively, merging `k` lists in pairwise rounds *is* `log2(k)` binary merges, so the expanded call tree is the same binary merge tree either way: a large `k` does several binary levels at once rather than removing any. Had I instead scanned all `k` fronts per item, the merge would be `O(nk)` and the same substitution would leave a factor of `k / log2(k)` behind.

**Best case and worst case.** No branch depends on the values: the split copies `n` items and every merge round writes every item exactly once, so the operation count depends only on `n` and the server counts, never on the input order. Repeating the substitution as a lower bound gives `n log2(n)` again, so best and worst case are both `O(n log n)`.

## Word Count

This document contains 474 words.
