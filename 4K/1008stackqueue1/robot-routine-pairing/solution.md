# Solution: Robot Routine Pairing

Treat `C` as +1 and `M` as -1. For each routine, calculate:

- `s`: its final balance.
- `m`: its minimum prefix balance, including the empty prefix of balance zero.

For routines `A` and `B`, their concatenation is valid exactly when
`s_A + s_B = 0`, `m_A = 0`, and `s_A + m_B >= 0`.

## Classification

- **Balanced:** `s = 0` and `m = 0`. Let their count be `z`.
- **First half:** `s > 0` and `m = 0`. Count these in `left[s]`.
- **Second half:** `s < 0` and `m = s`. Count these in `right[-s]`.
- Discard all other routines.

For a second half starting with `-s` units of energy, `m >= s` is necessary.
Its final prefix already has balance `s`, so `m <= s`; therefore `m = s`.
A routine with `s = 0` but `m < 0` cannot be rescued by a zero-balance partner.

## Counting

```text
answer = z * (z - 1)
for k = 1 to maximum routine length:
    answer += left[k] * right[k]
```

The first term excludes pairing a routine with itself. The second term counts
only the valid orientation; it must not be multiplied by two. Widen operands
before multiplication to avoid 32-bit overflow.

Each classification is necessary and sufficient by the concatenation conditions,
so every counted pair is valid and every valid pair is counted exactly once.

For `T` commands and maximum routine length `L`, time is O(n + T + L) and
auxiliary space is O(L), excluding the current routine string.

## Useful edge cases

One routine gives zero pairs. Repeated balanced strings still count by index.
A string such as `MC` is not balanced for this problem despite its final zero.
Opposite final balances alone are insufficient: `C` followed by `MMC` fails.
