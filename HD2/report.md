# HD2: Binary Search Heap

## Worked Example

The pairs `[(1, "a"), (5, "b"), (3, "c"), (2, "d"), (4, "e")]` arrive with the
priorities `[4, 9, 6, 8, 11]`.

Every insertion runs in two phases. The node first walks down the tree exactly as an
ordinary BST insert would and is hung on as a leaf, which is the only place its key
may legally sit. It can now outrank its parent, so it rises: while its priority beats
its parent's, one rotation lifts it above that parent. A rotation only re-hangs the
subtree sitting between the two nodes, so the key ordering never changes and the
single broken priority edge is repaired. The node drawn in green is the one being
inserted.

![](HD2/worked-example-1.svg){width=100%}

The last insertion shows both phases at once. Key 4 lands as a leaf three levels
down, then turns out to hold the largest priority in the tree, so it rotates three
times in a row and finishes as the root, with the whole tree rebuilt around it.

![](HD2/worked-example-2.svg){width=81%}

## Reasoning

The shape of a Binary Search Heap is decided by the priorities alone, not by the
order the keys arrive in. The root must be the node with the largest priority; its
key splits the remaining keys into those that belong on the left and those that
belong on the right, and the same argument applies inside each side. That is
precisely the tree an ordinary BST would build if the keys were handed to it in
decreasing order of priority.

This is what the priority buys. The real insertion order is chosen by whoever uses
the structure, and it may well be sorted — the order that degrades a plain BST into a
linked list. The BSH ignores that order and substitutes a random one, because the
priorities are drawn independently of the keys and every relative ordering of them is
equally likely. A binary search tree built from a random permutation has an expected
node depth of about $1.39\log_2 n$ and a height that stays $O(\log n)$ with high
probability, so the same bound carries over.

It is worth asking how a tall tree could still form. A long path can only exist if
the priorities decrease all the way down it, so a spine holding every node needs the
random draw to come out sorted in exactly the matching order: one permutation out of
$n!$. For only 20 keys that is roughly one chance in $2.4 \times 10^{18}$. Long
decreasing runs get exponentially less likely as they grow, which is why the height
sits near $\log n$ instead.

Removal runs the same machinery backwards. A node with two children cannot be
unhooked, so it is treated as though its priority had dropped below everything else
and is rotated downwards, always promoting the child with the larger priority, until
it has at most one child and can simply be spliced out.

The guarantee is probabilistic rather than absolute, which is the one thing an AVL
tree does better. In exchange, nothing an adversary does with the keys can provoke
the bad case, because the keys have no influence over the priorities.

## Evidence of Testing

![Compiling, then a session replayed under the address and undefined-behaviour sanitisers](HD2/screenshots/compile.png){width=100%}

![The worked example typed in. Every reported parent matches the final diagram, and removing the root re-roots the tree at 5](HD2/screenshots/run-worked-example.png){width=100%}

![Seven keys inserted in ascending order. The reported parents describe a tree of height 2 rather than the chain a plain BST would build](HD2/screenshots/run-ascending.png){width=82%}

![Removing a leaf, a node with one child, the root with two children, and a key that was never there; then updating an existing key and a missing one](HD2/screenshots/run-removal.png){width=82%}

## Word Count

This document contains 516 words.
