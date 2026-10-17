# Solution: Community Fund Ledger

Maintain a min-heap of tentatively approved amounts and their running sum.

```text
sum = 0
heap = empty min-heap
for each amount a in chronological order:
    push a into heap
    sum += a
    if sum < 0:
        sum -= pop minimum from heap
answer = heap size
```

## Why the greedy repair works

If the balance becomes negative, the tentative selection is infeasible and
at least one approval must be undone. Removing its smallest amount increases
the balance as much as possible while sacrificing only one transaction. This
is the greedy exchange: retain the same number of transactions with the best
remaining financial buffer, rather than commit to a more expensive payment.
Future transactions can only benefit from that larger buffer.

The removed amount must be negative. Removing it cannot reduce any earlier
prefix balance. One removal is enough: before adding `a`, the sum was
non-negative, and the heap minimum is at most `a`. Removing that minimum
therefore restores at least the previous balance.

Applying this repair after every transaction yields a feasible selection of
maximum cardinality. Decisions are tentative during the computation; this is
an offline selection problem, not a system that must irrevocably approve each
transaction on arrival.

## Why simpler rules fail

Always rejecting the newest unaffordable payment is not optimal. For
`5 -4 -3 -2`, that rule keeps only `5 -4`. The heap instead retracts `-4` and
keeps `5 -3 -2`, approving three transactions. Sorting the amounts is also
invalid because chronological order is part of the constraints.

Use 64-bit arithmetic for the sum: its magnitude can exceed 32-bit range.
A standard min-heap gives O(n log n) time and O(n) auxiliary space.

## Useful edge cases

All negative amounts give zero approvals. All non-negative amounts give `n`.
Zeros count as approvals, and a final positive balance is allowed.
