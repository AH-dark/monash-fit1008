# Stacks & Queues

## Scenario Justification

### Scenario 1 - The waiting list for seats to a show

A queue. Each waiting customer becomes a node holding their name, contact details and party size, and the queue holds those nodes in arrival order. Joining the list is one `enqueue` at the rear; when a seat is released the box office runs one `dequeue` and allocates that seat to the returned customer. Because the front is always the person who has waited longest, first-come-first-served fairness falls straight out of the FIFO ordering. A stack pops the newest arrival instead, so a latecomer takes the seat while the person who asked first can wait forever.

### Scenario 2 - List of followers of a user on TipTop

Neither. The objects are follower records (user id, display name, follow date), and the operations are: add a follower, remove one when they unfollow, test whether a given user is in the list, and read the list to display or count it. None of these act on one end only. A stack exposes just the top and a queue just the front, so removing a follower from the middle means draining every node into a second structure and putting them all back. An array or linked list, which can be searched and spliced at any position, models this properly.

### Scenario 3 - Browser History

A stack. Each visited page becomes a node holding its URL, title and scroll position. When the user follows a link, the page being left is pushed on top; pressing Back pops that top node and reloads it. LIFO is exactly the meaning of Back, because the top of the stack is always the most recently visited page, and repeated presses unwind the trail in reverse order. A queue would dequeue the oldest page, so the first Back press would jump to the page the session started on. A second stack holds popped pages so Forward works too.

## Evidence of Testing

![Compiling both builds with no warnings](P5/screenshots/compile.png){width=100%}

![Stack: `current_size` tracking, LIFO order, and empty-stack errors](P5/screenshots/stack-test.png){width=100%}

![Queue: FIFO order, empty-queue errors, and enqueueing again after the queue drains](P5/screenshots/queue-test.png){width=100%}

![The same operations under AddressSanitizer and UndefinedBehaviorSanitizer, reporting nothing](P5/screenshots/sanitizer-test.png){width=100%}

## Word Count

Scenario 1 is 95 words, Scenario 2 is 99 words, and Scenario 3 is 98 words.
