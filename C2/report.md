## Algorithm / Data Structure Explanation

Each received batch is copied and sorted by `likes` using the generic Merge Sort from C1. Merge
Sort takes $O(n \log n)$ time. The sorted array is then converted into a balanced binary search
tree by repeatedly choosing the middle item. Building this tree takes $O(n)$ time, so the complete
`add_batch` operation remains $O(n \log n)$. A generic linked list, adapted from C1, stores one tree
pointer per batch and appends each new batch in $O(1)$ time.

Every tree node records whether its post is active and whether its subtree contains any active post.
Removal uses binary-search-tree comparisons to find the matching likes, marks that node inactive,
and updates the flags on its search path. This takes $O(\log n)$ per batch. A threshold search also
follows tree paths and ignores inactive subtrees, taking $O(\log n)$ per batch. Scanning all $b$
batches therefore makes removal and querying $O(b \log n)$.

## Correctness Argument

Merge Sort orders every batch by likes before its tree is built. Choosing the middle item at each
step creates a binary search tree: every item in a node's left subtree has fewer likes, and every
item in its right subtree has more likes.

For one batch, `least_greater_than_node` considers two cases. If the current node has more likes
than the threshold, a valid post in its left subtree must be a better answer, so the method searches
left first. It returns the current post only when no smaller valid active post exists, and otherwise
continues right if the current post was removed. If the current node does not exceed the threshold,
neither it nor anything in its left subtree can qualify, so only the right subtree is searched.
Subtrees with no active posts are skipped. Therefore the returned post is exactly the least active
post above the threshold in that batch, or `nullptr` if there is none.

`least_popular_over_threshold` applies this search to every batch and keeps the candidate with the
fewest likes. The minimum of all batch minima is the minimum over every received post. Removed posts
cannot be returned because removal clears their active flag and updates all relevant subtree flags.
Thus the final pointer is correct, and it is `nullptr` exactly when no active post exceeds the
threshold.

## Evidence of Testing

![](C2/screenshots/compile.png){width=100%}

![](C2/screenshots/sample-run.png){width=100%}

![](C2/screenshots/edge-cases.png){width=100%}

## Word Count

This document contains 369 words.
