# Solution: Robot Routes Through a Dock

The connection to Stack Queue 1 is to **summarise each sequence by its balance
extrema, classify feasible halves, and count complementary balances** instead
of checking every pair. The new work is extracting those halves from a tree:
the incoming path is reversed, and endpoints must lie in different dock branches.

## 1. Use the tree condition before counting

Root the tree at station 1. A branch is the entire subtree of one child of
station 1, not just a single chain.

For non-root endpoints `u` and `v`, their unique simple path goes through
station 1 exactly when they are in **different branches**. Its actions are then

```text
reverse(dock-to-u actions) + (dock-to-v actions)
```

Here `+` between the expressions means concatenation. Checkpoint signs do not
change when traversed backwards.

This condition matters independently of parcel balances. Combining the two
root paths for endpoints in the same branch describes a walk with a repeated
corridor, not their simple path.

## 2. Summarise each dock-to-station path

Treat checkpoint `+` as +1 and checkpoint `-` as -1. For the path from the dock
to station `x`, record:

- `s_x`: the total balance.
- `lo_x`: the minimum prefix balance.
- `hi_x`: the maximum prefix balance.

Include the empty prefix, whose balance is zero, in both extrema.

A depth-first traversal computes these in constant time per edge. If the parent
has summary `(s, lo, hi)` and the next checkpoint has value `w`, the child has

```text
next_s  = s + w
next_lo = min(lo, next_s)
next_hi = max(hi, next_s)
```

### Reversing a path is not negating it

Let a path have length `L` and forward prefix balances `p_0, ..., p_L`, with
`p_0 = 0` and `p_L = s`. The first `k` actions in the reversed path are the
last `k` forward actions, so their sum is

```text
s - p_(L-k)
```

Therefore the minimum reversed prefix is `s - hi`, while its total remains `s`.

For example, dock-to-station actions `-+` have `(s, lo, hi) = (0, -1, 0)`.
They cannot be executed from an empty robot in the forward direction, but the
reversed actions `+-` are a valid first half. Testing only `lo == 0` for starts
would lose this route.

## 3. Derive the two roles

For a start station `u`, the first half begins empty and ends with `s_u`
parcels. It is feasible exactly when

```text
s_u - hi_u >= 0
```

Because the final prefix implies `hi_u >= s_u`, this is equivalent to
`hi_u == s_u`. Also `hi_u >= 0`, so every eligible start has `s_u >= 0`.
Put it in bucket `first[s_u]`.

To finish empty at `v`, we need `s_v = -s_u`. The second half starts with
`s_u` parcels, so its minimum load must satisfy

```text
s_u + lo_v >= 0
lo_v >= s_v
```

The final prefix implies `lo_v <= s_v`, so an eligible finish must have
`lo_v == s_v`, with `s_v <= 0`. Put it in bucket `second[-s_v]`.

Thus a candidate pair is valid exactly when all four conditions hold:

1. Its endpoints belong to different branches.
2. The start satisfies `hi_u == s_u`.
3. The finish satisfies `lo_v == s_v`.
4. Their bucket keys match: `s_u == -s_v`.

These conditions are necessary by the path and prefix arguments above. They are
sufficient because the first half never goes negative, its ending load covers
every prefix of the second half, and the final load is zero.

**Zero is an ordinary bucket, but not one shared class of balanced paths.**
A zero-total start needs `hi == 0`; a zero-total finish needs `lo == 0`.
The original `z * (z - 1)` formula cannot simply be copied here.

## 4. Count only across completed branches

Use two global frequency arrays, initially zero. They contain eligible starts
and finishes from branches already processed. Possible keys range from 0 to
`n - 1`, so arrays of length `n` suffice.

For each branch, traverse its vertices and query the global arrays, but do
**not** insert this branch into them yet. Keep its eligible keys in two local
lists. Merge those keys only after the whole branch has been queried.

```text
first  = zero-filled frequency array of length n
second = zero-filled frequency array of length n
answer = 0                                      // 64-bit integer

for each child r of the dock:
    local_first = empty list
    local_second = empty list

    traverse the subtree rooted at r, carrying (s, lo, hi) from the dock:
        if hi == s:
            answer += second[s]
            append s to local_first
        if lo == s:
            answer += first[-s]
            append -s to local_second

    for each key in local_first:
        first[key] += 1
    for each key in local_second:
        second[key] += 1

print answer
```

Both queries are needed. A current start may pair with a previous finish, or a
previous start may pair with a current finish. These are different orientations,
not two copies of one pair. Do not multiply the answer by two.

Each allowed pair is counted exactly once, when its later-processed branch is
queried. No pair within one branch is counted, because none of that branch's
vertices is in the global arrays during its queries. This also excludes pairing
a station with itself, without a separate correction term.

## 5. Work through Example 1

The dock has two branches, rooted at stations 2 and 5.

| Station | Branch root | s | lo | hi | Eligible role |
|---|---:|---:|---:|---:|---|
| 2 | 2 | 1 | 0 | 1 | Start, key 1 |
| 3 | 2 | 0 | 0 | 1 | Finish, key 0 |
| 4 | 2 | -1 | -1 | 1 | Finish, key 1 |
| 5 | 5 | -1 | -1 | 0 | Finish, key 1 |
| 6 | 5 | 0 | -1 | 0 | Start, key 0 |

Processing branch 2 first produces no matches. In branch 5, station 5 matches
start 2, and station 6 matches finish 3. The answer is 2.

If all buckets were combined without branch filtering, start 2 would also
match finish 4. The artificial dock walk has actions `++--`, but the actual
simple path from 2 to 4 does not visit the dock. This is a concrete overcount,
not an implementation detail.

## Complexity and implementation boundaries

Each edge is traversed a constant number of times, and each eligible endpoint
is queried and inserted once. Time is O(n), and auxiliary space is O(n),
including the tree, frequency arrays, traversal stack, and local key lists.

Use an explicit traversal stack: a chain of 200000 stations can overflow the
language's call stack. Do not construct a separate root-path string for each
station; on a chain that would take quadratic total space or copying time.

A single dock branch gives zero, even when its endpoint summaries match.
All `+` or all `-` checkpoints also give zero. Repeated summaries count once
per station, and the answer can exceed a 32-bit integer: a star with 100000
`+` leaves and 99999 `-` leaves has 9999900000 valid ordered pairs.

## What to carry back to Stack Queue 1

The reusable object is a path's **total and prefix extrema**, not its story or
literal command characters. Reversal changes which extremum matters; a tree
adds a compatibility restriction beyond balances. Keeping summaries separate
from counting constraints lets the same classification-and-bucketing algorithm
handle both changes without enumerating all endpoint pairs.
