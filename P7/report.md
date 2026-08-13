# Invariant Proofs

## Subtask 1 - Synthesising Invariants

**Divide by 3.** `count` holds the number of values divisible by 3 among the first `i` values of `arr` (`arr[0]` to `arr[i-1]`).

**Sum of primes.** `total` holds the sum of every prime strictly less than `i`. At termination (`i = n`) that is the sum of the primes below `n`, not the sum of the first `n` primes: for `n = 5` it returns 5, not 28. The invariant is sound; the comment is not.

**Shaker sorting.** `j = n-1-i`; `arr[0]` to `arr[i-1]` hold the `i` smallest values of the original array in ascending order; `arr[j+1]` to `arr[n-1]` hold the `i` largest in ascending order; `arr[i]` to `arr[j]` hold the rest in any order, none smaller than any value in the prefix and none larger than any in the suffix; and the array is a permutation of the original.

## Subtask 2 - Invariant Proof for `div_3`

**Full Proof - `div_3` computes the number of values in `arr` that are divisible by 3.**

The invariant that holds at the beginning of each loop (line 6) is "`count` holds the number of values divisible by 3 among the first `i` values of `arr`".

**Initialisation:** The first time the invariant code is reached, `count = 0` and `i = 0`. The first 0 values contain nothing, so the number of them divisible by 3 is 0, and the invariant holds.

**Maintenance:** Let `k` be an integer such that `0 <= k < n`. Suppose the invariant holds for `i = k`; that is, `count` holds the number of values divisible by 3 among the first `k` values of `arr`. Then, we execute lines 7 to 9 - one of two scenarios occur:

Case 1: The `k+1`th value, `arr[k]`, is divisible by 3. Then `arr[k] % 3` is 0, the condition is true, and `count` is increased by one. The first `k+1` values are the first `k` values plus `arr[k]`, which must be counted, so their count is one more than the count of the first `k` values. Since `count` held that earlier count (our maintenance assumption) and has just been increased by one, it now holds the number of values divisible by 3 among the first `k+1` values.

Case 2: The `k+1`th value, `arr[k]`, is not divisible by 3. Then `arr[k] % 3` is non-zero, the condition is false, and `count` is not updated. Because `arr[k]` must not be counted, the count of the first `k+1` values equals that of the first `k` values, which `count` already holds. So `count` still holds the number of values divisible by 3 among the first `k+1` values.

In either case, `count` holds the number of values divisible by 3 among the first `k+1` values of `arr`.

Then, we execute the loop iteration code `i++`, in other words, we set `i = k+1`.

Then, the invariant line is reached again. We know that:

- `count` holds the number of values divisible by 3 among the first `k+1` values
- `i = k+1`

So we have: `count` holds the number of values divisible by 3 among the first `k+1 = i` values of `arr`. And so the invariant holds.

**Termination:** `i` starts at 0 and grows by one per iteration, so the loop exits the first time `i` reaches `n`. At the final occurrence of the invariant, before loop exit, we have `i = n`. From our maintained invariant, this implies `count` holds the number of values divisible by 3 among the first `n` values of `arr`, in other words among every value of `arr`. That `count` is returned, so `div_3` computes the correct value.

## Subtask 2 Word Count

Subtask 2 contains 436 words.
