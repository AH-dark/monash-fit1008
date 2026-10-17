# Problem Solving Playbook: Heap 1

Original problem: [Heap 1](https://judge.monashaps.com/problem/1008heap1).

The compiled report opens with the original handwritten Problem Notes from
`1008heap1-note.pdf`. The following pages contain my own problem.

# My Original Problem: Community Fund Ledger — Audit Deadlines

## Problem

A community fund has one auditor and `n` grant applications. Application `i`
requires `p_i` hours of uninterrupted auditing and must be finished no later
than hour `d_i` to qualify for funding.

All applications are available at time zero. The auditor may choose any subset
and process it in **any order**, but can work on only one application at a time.
An audit cannot be paused, split, or shared with another auditor. Finishing
exactly at the deadline is allowed. Every completed application has equal value.

Find the maximum number of applications that can qualify for funding.
The order of applications in the input has no scheduling significance.

## Input

The first line contains `n`. Each of the next `n` lines contains two integers
`p_i d_i`: the required auditing time and the deadline of application `i`.

- `1 <= n <= 200000`.
- `1 <= p_i, d_i <= 1000000000`.

## Output

Print the maximum number of applications that can be completed on time.
You do not need to output the schedule.

## Example 1

Input

```text
4
2 9
6 6
2 8
3 7
```

Output

```text
3
```

Audit applications 4, 3, and 1 in that order. They finish at hours `3`, `5`,
and `7`, meeting deadlines `7`, `8`, and `9` respectively.

Starting with the earliest-deadline application, application 2, and never
reconsidering it allows only two applications to finish on time. All four
applications require 13 hours, but every deadline is at most 9, so three is
optimal.

## Example 2

Input

```text
3
4 3
2 3
1 1
```

Output

```text
2
```

Audit application 3 and then application 2. They finish exactly at their
respective deadlines. Application 1 cannot meet its deadline even on its own.

## Hints

Try these in order before opening the solution:

1. Suppose a feasible schedule processes a later-deadline application immediately
   before an earlier-deadline application. What happens if you swap them?
2. Once you have chosen an order, which prefix constraints must a selected set
   satisfy? Why is checking only the final deadline insufficient?
3. A newly considered application makes a prefix too long. Must that particular
   application be rejected, or could removing an earlier choice be better?
4. If one application must be removed, which removal leaves the most time for
   future applications? Can one removal always repair the current violation?


