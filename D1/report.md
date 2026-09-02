# D1: Augmented Binary Search Tree

## Reasoning - What Nodes Are Impacted by Insertions

Inserting a value follows one search path from the root to the new leaf. The new node belongs to
the subtree of every ancestor on that path. Therefore, each ancestor's `node_count` increases by
one. Its `value_range` can also change if the inserted value becomes that subtree's new minimum or
maximum. The new leaf must be initialised with a count of one and a range containing only its own
value.

Nodes outside the search path cannot change either answer. Their subtrees contain exactly the same
nodes and values as before the insertion. Consequently, insertion only needs to update the new node
and its ancestors while the recursive calls return. This touches at most one node per tree level, so
maintaining both stored properties takes $O(h)$ time, where $h$ is the tree height.

In the diagram, inserting 35 follows 50, 30, and 40. Those orange ancestors are updated; the grey
subtrees are unaffected.

![Insertion path and affected nodes](D1/diagram.svg)

## Word Count

Word count: 151
