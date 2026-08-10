# Sorting on Hardware Report

## Reasoning

Posts follow one ordering rule: more likes come first, and when likes are equal the smaller timestamp comes first.

**Cost model.** Copying `posts[i]` into a local `Post` counts as one read, and putting a `Post` back into `posts[i]` counts as one write. Each named temporary `Post` costs one storage operation. Loop counters, indexes and flags use the ten free variables, so I do not charge for them. All array accesses go through two helper functions, so no operation is missed in the count. I assume `n` is valid, the costs are not negative, and the posts arrive in some random order rather than a specially chosen bad one.

**Why the choice has to happen at runtime.** The three algorithms make a similar number of comparisons, but they pay for them very differently, so none of them is always the cheapest:

- Selection Sort reads everything that is left on every pass (about `n²/2` reads) but writes at most twice per pass, so about `2n` writes in total. It wins when writing is expensive.
- Insertion Sort only moves the posts that are in the wrong place, and moving one post is 1 write where a swap is 2. It wins on ordinary mixed data and when reading is expensive.
- Bubble Sort stops as soon as a pass makes no swap, so an almost sorted array only needs a couple of passes, but every wrong pair costs 2 writes. It wins on almost sorted input when writing is cheap.

**The decision.** `sort_posts` first scans the array once, reading each post a single time by remembering the previous one. If no neighbours are out of order the array is already sorted and the function stops. Otherwise the fraction of neighbours that are out of order is used as a measure of how messy the array is, which gives an estimate of how many pairs are the wrong way round. I then work out the number of reads, writes and storage slots each algorithm would need, multiply them by the given costs, and run the cheapest one. This estimate is exact for sorted and backwards input and sensible for normal data; a rotated array is the main case where it guesses too low.

Two extra savings apply everywhere: Selection Sort skips a swap when the right post is already in place, and Insertion Sort skips writing the key back when it never moved.

The returned number is added up from the operations that actually happened, not from the guess, and is capped at `INT_MAX` because the function must return an `int`.

## Evidence of Testing

```text
[TEST] Already sorted, likes tied so timestamp decides
n = 4, write = 15, read = 5, store = 1
Before: A(50, t=100) -> B(50, t=120) -> C(30, t=90) -> D(10, t=150)
After : A(50, t=100) -> B(50, t=120) -> C(30, t=90) -> D(10, t=150)
Chosen plan: already sorted, only scanned
Estimated cost: 22
Result: PASS

[TEST] Backwards order
n = 5, write = 1, read = 1, store = 1
Before: A(1, t=100) -> B(2, t=90) -> C(3, t=80) -> D(4, t=70) -> E(5, t=60)
After : E(5, t=60) -> D(4, t=70) -> C(3, t=80) -> B(2, t=90) -> A(1, t=100)
Chosen plan: Selection Sort
Estimated cost: 28
Result: PASS

[TEST] Equal likes need the timestamp rule
n = 5, write = 4, read = 3, store = 2
Before: Late(100, t=500) -> Low(20, t=100) -> Early(100, t=200) -> Middle(100, t=350) -> High(150, t=700)
After : High(150, t=700) -> Early(100, t=200) -> Middle(100, t=350) -> Late(100, t=500) -> Low(20, t=100)
Chosen plan: Insertion Sort
Estimated cost: 109
Result: PASS

[TEST] Mixed posts, reading is expensive
n = 8, write = 1, read = 12, store = 1
Before: P1(40, t=300) -> P2(95, t=500) -> P3(40, t=100) -> P4(10, t=200) -> P5(75, t=250) -> P6(95, t=150) -> P7(60, t=400) -> P8(10, t=50)
After : P6(95, t=150) -> P2(95, t=500) -> P5(75, t=250) -> P7(60, t=400) -> P3(40, t=100) -> P1(40, t=300) -> P8(10, t=50) -> P4(10, t=200)
Chosen plan: Insertion Sort
Estimated cost: 432
Result: PASS

[TEST] Same mixed posts, writing is expensive
n = 8, write = 15, read = 2, store = 1
Before: P1(40, t=300) -> P2(95, t=500) -> P3(40, t=100) -> P4(10, t=200) -> P5(75, t=250) -> P6(95, t=150) -> P7(60, t=400) -> P8(10, t=50)
After : P6(95, t=150) -> P2(95, t=500) -> P5(75, t=250) -> P7(60, t=400) -> P3(40, t=100) -> P1(40, t=300) -> P8(10, t=50) -> P4(10, t=200)
Chosen plan: Selection Sort
Estimated cost: 211
Result: PASS

[TEST] Almost sorted, reading is expensive
n = 8, write = 1, read = 20, store = 1
Before: N1(90, t=10) -> N2(80, t=20) -> N3(70, t=30) -> N4(50, t=50) -> N5(60, t=40) -> N6(40, t=60) -> N7(30, t=70) -> N8(20, t=80)
After : N1(90, t=10) -> N2(80, t=20) -> N3(70, t=30) -> N5(60, t=40) -> N4(50, t=50) -> N6(40, t=60) -> N7(30, t=70) -> N8(20, t=80)
Chosen plan: Bubble Sort
Estimated cost: 466
Result: PASS

[TEST] Every post is the same
n = 3, write = 5, read = 5, store = 5
Before: S1(25, t=70) -> S2(25, t=70) -> S3(25, t=70)
After : S1(25, t=70) -> S2(25, t=70) -> S3(25, t=70)
Chosen plan: already sorted, only scanned
Estimated cost: 25
Result: PASS

[TEST] Only one post
n = 1, write = 5, read = 5, store = 5
Before: Only(42, t=123)
After : Only(42, t=123)
Chosen plan: nothing to do
Estimated cost: 0
Result: PASS

[TEST] 200 random posts, writing is expensive
n = 200, write = 20, read = 1, store = 1
Chosen plan: Selection Sort
Estimated cost: 28104
Result: PASS

[TEST] 200 random posts, reading is expensive
n = 200, write = 1, read = 20, store = 1
Chosen plan: Insertion Sort
Estimated cost: 222314
Result: PASS

[TEST] 200 random posts, everything costs the same
n = 200, write = 5, read = 5, store = 5
Chosen plan: Insertion Sort
Estimated cost: 104095
Result: PASS

All tests completed.
```

## Word Count

This document contains 443 words (excluding the test output).
