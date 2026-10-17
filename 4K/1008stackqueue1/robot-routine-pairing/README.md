# Robot Routine Pairing

## Problem

A robot starts with zero units of energy. Its controller stores `n` routines,
each represented by a non-empty string containing two commands:

- `C`: charge one unit of energy.
- `M`: spend one unit of energy to move.

Choose two **distinct routine indices** `(i, j)` and execute routine `i`,
followed immediately by routine `j`. Commands cannot be removed or reordered,
and there is no charging or energy reset between the routines.

A pair is valid if the robot's energy never becomes negative and is exactly
zero after both routines finish. There is no upper limit on stored energy.

Count the valid **ordered** pairs. Routines with identical command strings
still have different indices, and `(i, j)` and `(j, i)` are different choices.

## Input

The first line contains `n`. Each of the next `n` lines contains one routine.

- `1 <= n <= 200000`.
- Every routine contains only `C` and `M`.
- The total number of commands is at most `200000`.

## Output

Print the number of valid ordered pairs. Use a 64-bit integer for the answer.

## Example 1

```text
Input
6
CM
CCMM
C
M
MMC
MC

Output
3
```

The valid index pairs are `(1, 2)`, `(2, 1)`, and `(3, 4)`.
Routine 6 ends at zero but cannot start from zero energy.

## Example 2

```text
Input
4
CC
MM
CC
MM

Output
4
```

Either `CC` routine can precede either `MM` routine.

## Learning focus

Derived from Stack Queue 1: summarise a sequence using its total balance and
minimum prefix balance, then count compatible summaries rather than testing
all pairs. See [the solution discussion](solution.md).
