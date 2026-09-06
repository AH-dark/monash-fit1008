# P9: List of Followers

## Time Complexity of `add_follower`

Let $n$ be the number of followers already stored for the user and $c$ be the length of the hash
table chain searched. Usernames are limited to 50 characters, so copying or comparing one username
has constant cost.

**Best case.** The user has no existing record and their hash table position is empty. The failed
search, one-element array allocation, serialisation and insertion each take constant time, giving
$O(1)$.

**Worst case.** The user already has $n$ followers and the new follower is not among them.
Deserialising the record visits all $n$ names. Checking for a duplicate, copying into the enlarged
array and serialising the new record each also visit $n$ names. With normal constant-time hash table
access, these consecutive linear operations give $O(n)$ overall.

If many usernames collide at one hash table position, searching and updating must also traverse its
chain. Including this exceptional collision cost, the worst case is $O(n + c)$.

## Evidence of Testing

![](P9/screenshots/compile.png){width=100%}

![](P9/screenshots/sample-run.png){width=100%}

## Word Count

This document contains 152 words.
