# HD1: Monotonic Stack

## Description of the Data Structure

A monotonic stack is an ordinary stack carrying one extra promise: read from the
bottom to the top, its values are always sorted. It exposes the same interface as a
normal stack — push, pop, top and empty — and only push behaves differently. Before
a new value is placed on top, every value already on top that would break the
ordering is popped and thrown away. A stack kept decreasing therefore discards
everything less than or equal to the incoming value first. Nothing about that needs
library support, so the one in this submission is written by hand as a chain of
nodes, with `push`, `pop`, `top_index` and `is_empty`, plus the shared discard step
`pop_opened_by` that `push` itself calls to restore the ordering.

Throwing data away sounds destructive, but the discarded entries are exactly the
ones that can never matter again. If a new element is both later in the sequence and
at least as extreme as an older one, the older element is dominated: any future
query the old element could have answered is answered at least as well by the new
one, which is also closer. The stack is therefore not a record of everything seen,
but a summary of the prefix seen so far — a staircase of the candidates still worth
keeping.

That summary is what makes the structure useful. Monotonic stacks answer "nearest
element" questions — the nearest greater element to the left, the nearest smaller
element to the right, and so on — in a single linear sweep. Because the contents are
ordered and the most recent candidate sits on top, the answer for the current
position is read straight off the top instead of being searched for. Classic
applications include the largest rectangle in a histogram, the stock span problem,
daily temperatures, and trapping rain water.

This assignment is another instance. Sweeping the corridor from top to bottom, the
stack holds gates whose clearance is strictly decreasing from the bottom of the
stack to the top, so the top is always the weakest gate that could still stop
somebody climbing from further down. Each room contributes two events. Its keycard
retires every stacked gate that the card opens, because a climber arriving from
below now carries that card, which is one direct call to `pop_opened_by`. The gate
above the room is then pushed, and `push` hides any earlier gate no stronger than
itself, because that climber must pass the new gate first. Both events discard from
the top, which is why the same routine serves both. Whatever survives on top is the
nearest remaining blocker, and the number of gates the room can open is the distance
to it.

## Why?

It is a stack because every element it discards is one of the most recently added,
and every element it reports is the most recently added survivor. Both happen at the
same end. Scanning the corridor in one direction, a keycard opens the weak gates
nearest above it first, so gates die in reverse order of arrival. Last in, first out
is the shape of the problem, not a convenience.

A monotonic queue keeps the same sorted invariant on a double-ended queue. It pushes
and pops at the back exactly as this stack does, but it also pops from the front to
discard elements that have left a sliding window, so the front reports that window's
extremum.

Being two-sided is what makes it the weaker structure here, and the cost is concrete
rather than asymptotic. Every element must stay removable from both ends, so each
node carries two links instead of one, or a circular buffer carries two indices plus
wrap-around arithmetic. Every operation tests two boundaries where the stack tests
one, and an element can now leave by either end rather than simply being popped off
the top. Here that overhead buys nothing: with no window, the front is inspected once
per room and never removes anything.

The second end also points the wrong way. We want the nearest surviving gate above
the current room — the most recent candidate, sitting at the back, the end the stack
already uses. FIFO order would surrender the oldest candidate first, the gate
furthest up the corridor, which is the opposite answer. A monotonic queue would still
finish in $O(n)$, but it pays per element for a second end that is idle or wrong.
Looking at one end is not a restriction the stack suffers; it is why it is cheaper.

## Complexity

A single push is genuinely not $O(1)$. Restoring the invariant may pop every entry
currently held, so one operation can cost time proportional to the size of the
stack, which in the worst case is the whole input. The `5 4 3 2 1` test is exactly
this shape: four gates accumulate, then a single clearance 9 keycard opens all of
them at once.

The total across $p$ operations is still $O(p)$, because that expensive step is paid
for in advance. Each index is pushed at most once, since the sweep moves forward and
never revisits a position, and once popped an index is discarded permanently and can
never return. The number of pops over the entire run is therefore bounded by the
number of pushes, which is at most $p$. Together that is at most $2p$ elementary
stack movements plus constant work per operation, giving $O(p)$.

The accounting argument says the same thing directly. Charge every push two credits:
one pays for the push itself, the other is deposited on the element to fund its
eventual removal. Every pop is then prepaid, the balance never goes negative, and
the total charge over $p$ operations is $2p = O(p)$. Each operation costs $O(1)$
amortised even though no individual operation is guaranteed to.

The trap is summing one operation's worst case over all operations. That
over-counts, because the iteration able to empty the stack is only able to do so
because earlier iterations were cheap enough to fill it. In `solve` the loop body
runs $n$ times and pushes at most once per room, so the function is $O(n)$ overall.

## Testing Evidence

![](HD1/screenshots/compile.png){width=100%}

![](HD1/screenshots/sample-run.png){width=100%}

![](HD1/screenshots/edge-cases.png){width=100%}

## Word Count

This document contains 1007 words.
