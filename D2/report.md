# D2: Infinite Hash Table

## Data Structure Similarity

The ContactBook is a **trie**, also known as a prefix tree.

Each book is a tree node, and its 27 slots are that node's outgoing edges: one per
letter, plus a terminator. Because a book at depth $d$ hashes on character $d$, the
path followed from the root to any contact spells out that contact's nickname one
character at a time. Position encodes the prefix rather than a scrambled value,
which is exactly what separates a trie from a hash table.

The hash function is why the entries look ordered. It maps a letter to its alphabet
index instead of mixing the key, so slot order is alphabetical order, and reading a
book's slots from 0 to 25 visits its contacts in sorted order. Slot 26 plays the
trie's end-of-word role. It holds the nickname that has run out of characters at
that depth, which is how `alex` and `alexander` can both be stored.

`search` is an ordinary trie prefix query. It descends one character per level, and
once the query is exhausted every contact below that point must begin with it, so
the answer is simply whether that subtree is non-empty.

Removal sharpens the comparison. Collapsing a book that holds one contact deletes a
chain that no longer distinguishes anything, giving a compressed trie, or radix
tree, where a node survives only where keys genuinely diverge.

The complexities agree. Insert, retrieve, remove and search each cost $O(k)$ for a
nickname of length $k$, because every level does constant work and there is one
level per character. That bound depends on key length, not on how many contacts are
stored, which is a trie's characteristic behaviour rather than a hash table's.

## Testing Evidence

![](D2/screenshots/compile.png){width=100%}

![](D2/screenshots/sample-run.png){width=100%}

![](D2/screenshots/edge-cases.png){width=100%}

## Word Count

This document contains 284 words.
