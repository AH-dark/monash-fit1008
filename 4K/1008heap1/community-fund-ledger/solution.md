# Solution: Community Fund Ledger — Audit Deadlines

The useful connection to Heap 1 is **tentatively select, then undo the worst
selection when a prefix becomes infeasible**. Here the input is not already in
the right order, and the resource constraint must first be derived from a
scheduling problem.

## 1. Derive the processing order

Consider two adjacent applications `A`, then `B`, with `d_A > d_B`, in a
feasible schedule. Let their starting time be `t`. Feasibility gives

```text
t + p_A + p_B <= d_B
```

After swapping them, `B` finishes no later than before, and `A` finishes at
`t + p_B + p_A <= d_B < d_A`. Neither application becomes late, and all other
completion times stay unchanged.

Repeated swaps put any feasible selected set into nondecreasing deadline order.
Therefore sort all applications by deadline before making selections. Ties can
be processed in either order. There is no benefit to leaving the auditor idle,
because every application is available at time zero.

In this order, feasibility means that **every selected prefix** has total
auditing time at most the deadline of its last application.

## 2. Repair an overloaded prefix

Maintain a max-heap of the durations of selected applications and their sum.

```text
sort applications by nondecreasing deadline
elapsed = 0                         // 64-bit integer
selected = empty max-heap

for each application (duration, deadline):
    push duration into selected
    elapsed += duration
    if elapsed > deadline:
        elapsed -= pop maximum from selected

answer = size of selected
```

The heap is a collection of tentative selections, not their execution order.
The eventual schedule processes the surviving applications by deadline.

For Example 1:

| Application considered | Duration | Deadline | Repair | Retained total | Count |
|---|---:|---:|---|---:|---:|
| 2 | 6 | 6 | None | 6 | 1 |
| 4 | 3 | 7 | Remove application 2 | 3 | 1 |
| 3 | 2 | 8 | None | 5 | 2 |
| 1 | 2 | 9 | None | 7 | 3 |

### Why one removal is enough

Before adding the current application, the retained total is at most the
previous deadline, hence at most the current deadline `d`. If the new duration
is `p`, the largest selected duration `q` satisfies `q >= p`. Thus

```text
new total after removal = old total + p - q <= old total <= d
```

Removing any application also cannot make an earlier completion time later.
Consequently the retained schedule remains feasible after every iteration.

## 3. Why removing the longest preserves an optimum

Consider the current deadline-ordered list of applications not previously
removed. At its first overloaded prefix, ending at application `j`, let `x` be
an application with the largest duration in that prefix.

Every feasible schedule must omit at least one application from this prefix:
all its deadlines are at most `d_j`, but their combined duration exceeds `d_j`.
Take an optimal selected set.

- If it already omits `x`, discarding `x` changes nothing.
- Otherwise it omits some other prefix application `y`. Replace `x` by `y`
  and schedule the new selected set by deadline.

This replacement preserves feasibility:

1. Before position `j`, the selected applications are a subset of the original
   feasible prefix before `j`; deleting applications cannot violate a deadline.
2. At position `j`, if application `j` is retained, the selected total is at most
   the whole overloaded prefix minus `p_x`. The one-removal argument above
   proves that this is at most `d_j`.
3. After position `j`, the replacement has not increased the selected total,
   because `p_y <= p_x`, so no later deadline becomes harder to meet.

The replacement keeps the same number of applications and omits `x`. Therefore
there is always an optimal answer that agrees with this removal. Repeating the
argument justifies every removal. When no violation remains, all surviving
applications can be audited, so the algorithm attains the maximum count.

## 4. What transfers from Heap 1

| Idea | Heap 1 | Audit scheduling |
|---|---|---|
| Relevant order | Given sequence order | Deadline order, justified by swapping |
| Feasibility | Selected prefix sum is nonnegative | Selected prefix duration is within its deadline |
| Repair | Remove the smallest signed value | Remove the largest positive duration |
| Preserved resource | Largest remaining balance after one removal | Most free time after one removal |

The sign change is not the main insight: **first identify the nested prefix
constraints, then choose a data structure that can revoke the most damaging
selected item**. A max-heap can equivalently be implemented by storing negated
durations in a min-heap.

## 5. Tempting approaches that fail

- **Keep the input order.** For `(2, 100), (3, 3)`, both fit when the second
  application is processed first, but not in input order.
- **Sort by shortest duration and execute in that order.** The same example
  misses the tight deadline, even though a feasible two-application schedule exists.
- **Sort by deadline, then irrevocably reject any application that no longer
  fits.** Example 1 shows why the previously accepted six-hour audit must instead
  be reconsidered.
- **Check only the final deadline.** For `(4, 3), (1, 100)`, the total of 5 is
  below 100, but the first application can never finish on time.

## Complexity and boundaries

Sorting and heap operations take O(n log n) time and O(n) auxiliary space.
Use a 64-bit integer for `elapsed`: durations can sum to `2 * 10^14`.

All applications may be impossible, giving zero. Equal deadlines are allowed,
and equality at a deadline is feasible: repair only when `elapsed > deadline`.
