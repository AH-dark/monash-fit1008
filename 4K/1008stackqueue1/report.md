# Problem Solving Playbook: Stack Queue 1

Original problem: [Stack Queue 1](https://judge.monashaps.com/problem/1008stackqueue1).

The compiled report opens with the original handwritten Problem Notes from
`1008stackqueue1-note.pdf`. The following pages contain my own problem.

# My Original Problem: Robot Routes Through a Dock

## Problem

A warehouse has `n` stations connected by `n - 1` undirected corridors, forming
a tree. Station 1 is the central dock. Each corridor contains one automatic
checkpoint:

- `+`: the robot receives one parcel when it crosses the corridor.
- `-`: the robot delivers one parcel when it crosses the corridor; it cannot
  cross if it is carrying no parcels.

**The checkpoint performs the same action in either direction.** Reversing a
journey reverses the order of checkpoints, not the meaning of their labels.
There is no limit on the robot's carrying capacity, and visiting a station
itself has no effect.

Choose an ordered pair of distinct stations `(u, v)`, neither of which is
station 1. The robot starts at `u` with no parcels and follows the **unique
simple path** to `v`, without detours or repeated corridors.

Count the pairs for which:

1. The path visits station 1 strictly between its endpoints.
2. Every delivery is possible when it is reached.
3. The robot arrives at `v` carrying exactly zero parcels.

Candidate journeys are evaluated independently; checkpoint supplies never run
out. Endpoints may be internal stations, not just leaves. Stations with the
same surrounding labels are still different endpoints, and `(u, v)` and
`(v, u)` are different choices.

## Input

The first line contains `n`. Each of the next `n - 1` lines contains `a b c`,
representing a corridor between stations `a` and `b` with label `c`.

- `2 <= n <= 200000`.
- `1 <= a, b <= n`, with `a != b`.
- `c` is `+` or `-`.
- The corridors form a tree.

## Output

Print the number of valid ordered pairs. Use a 64-bit integer for the answer.

## Example 1

Input

```text
6
1 2 +
2 3 -
3 4 -
1 5 -
5 6 +
```

Output

```text
2
```

The valid pairs are:

- `(2, 5)`: path `2 -> 1 -> 5`, with actions `+-`.
- `(6, 3)`: path `6 -> 5 -> 1 -> 2 -> 3`, with actions `+-+-`.

The reverse journey from 3 to 6 starts with a delivery and is invalid.
Pair `(2, 4)` is not allowed: its simple path is `2 -> 3 -> 4`, which does not
visit station 1. Sending it via the dock would repeat a corridor, not follow
the simple path.

## Example 2

Input

```text
5
1 2 +
1 3 +
1 4 -
1 5 -
```

Output

```text
4
```

Either station 2 or 3 can be the start, and either station 4 or 5 can be the
finish. None of the reverse orientations is valid.

## Hints

1. Root the tree at station 1. When does the simple path between two non-root
   stations pass through the root?
2. Imagine splitting an eligible route at the dock. Which constant-size summary
   tells you whether each half can be executed with a given initial load?
3. A traversal naturally reads checkpoints from the dock towards a station.
   The first half of a journey goes the other way. Can you derive its minimum
   prefix balance from the forward path's total and **maximum** prefix balance?
4. Compatible route halves can still belong to the same root branch. How can
   you count matches against completed branches without counting those pairs?


