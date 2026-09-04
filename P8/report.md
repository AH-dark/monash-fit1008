# P8: Tree Structures

## Time Complexity of `print_trending`

Let $n$ be the posts still waiting in the heap and $u$ the number of users already shown, which is
the BST's size.

Each of the $k$ iterations does two things. `extract_max` moves the last post to the root and sinks
it; a heap is a complete tree, so this costs $O(\log n)$. The post is then recorded in the BST, which
walks from the root down to find the user, inserting a new node if there is none. That walk costs
$O(h)$, where $h$ is the BST height. One iteration is therefore $O(\log n + h)$, and the whole call
is $O(k(\log n + h))$.

**Best case.** Usernames keep the BST bushy, so $h = O(\log u)$ and the call is
$O(k(\log n + \log u))$.

**Worst case.** Usernames arrive in sorted order, so the BST degenerates into a line, $h = O(u)$, and
the call is $O(k(\log n + u))$.

The loop also stops as soon as the heap empties, so fewer than $k$ posts remaining means fewer
iterations, and an empty heap costs $O(1)$.

## Evidence of Testing

![](P8/screenshots/compile.png){width=100%}

![](P8/screenshots/sample-run.png){width=100%}

![](P8/screenshots/edge-cases.png){width=100%}

## Word Count

This document contains 189 words.
