# Community Fund Ledger

## Problem

A community fund starts with a balance of zero. Its treasurer receives a list
of `n` proposed transactions in chronological order. Transaction `i` changes
the balance by `a_i`: a positive value is a donation, a negative value is a
payment, and zero is an administrative record with no financial effect.

The treasurer knows the entire list in advance and may approve or reject each
transaction. Approved transactions must keep their original order, and the
balance must never become negative after any approved transaction. Rejected
transactions have no effect. Borrowing and reordering are not allowed.

What is the maximum number of transactions that can be approved? Every approved
transaction, including a zero-value record, counts as one. The final balance
does not need to be zero.

## Input

The first line contains `n`. The second line contains `n` integers `a_i`.

- `1 <= n <= 200000`.
- `-1000000000 <= a_i <= 1000000000`.

## Output

Print the maximum number of approved transactions.

## Example 1

Input

```text
4
5 -4 -3 -2
```

Output

```text
3
```

Approve transactions 1, 3, and 4. The balances are `5`, `2`, and `0`.
Keeping the payment of 4 would leave room for neither later payment, giving
only two approved transactions.

## Example 2

Input

```text
3
-4 -1 0
```

Output

```text
1
```

Both payments must be rejected, but the zero-value record can be approved.

## Learning focus

Derived from Heap 1: tentatively accept each item, then use a min-heap to undo
the most expensive choice if a prefix becomes infeasible. See
[the solution discussion](solution.md).
