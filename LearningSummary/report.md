# FIT1008 Learning Summary Report

**Desired grade: High Distinction**

## 1. Self-assessment

I am seeking a High Distinction because my portfolio demonstrates more than the ability to produce working programs. It shows that I can select suitable data structures, explain why an algorithm is correct, analyse its cost, and adapt its underlying ideas to a different problem. My strongest evidence is the connection between the foundational work, the advanced data structures, and the Problem Solving Playbook.

The foundational work establishes my implementation skills. P1 records tests for ascending, unsorted and duplicate-value arrays. P3 explores an array-based collection linked across separate nodes, including operations that cross a node boundary. P5 connects the behaviour of stacks and queues to the operations a real application requires. Its follower-list example is important: neither structure is appropriate simply because both can store records. The required access and removal operations must determine the choice. These tasks support my ability to reason about interfaces, representation and boundary cases rather than only the normal execution path.

My sorting and complexity work shows that I can evaluate efficiency under different assumptions. In P2, reading, writing and temporary storage have separate costs. Choosing an algorithm therefore requires more than quoting its Big-O complexity. The report also identifies a limitation of the disorder estimate: it can underestimate a rotated array. In P4, I derive operation counts and compare the predicted growth with recorded timings. In P6, pairwise merging avoids scanning every list head for every output item. Together, these tasks demonstrate that I can relate an implementation's actual operations to its theoretical cost without treating an estimate as a guarantee.

P7 provides explicit evidence of correctness reasoning through initialisation, maintenance and termination. It also distinguishes the sum of primes below a limit from the sum of the first few primes: a plausible comment is not a substitute for the program's actual specification. C1 extends implementation to generic structures and ordering rules, while C2 combines sorting, balanced trees and a collection of batches to answer queries. D1 shows how subtree information can be maintained by updating the insertion path rather than recomputing the whole tree. D2 connects character-by-character lookup with a trie. These tasks demonstrate that I can recognise how familiar structures can be combined or extended.

HD1 and HD2 are my clearest evidence of deeper analysis. HD1 explains why dominated candidates can be removed from a monotonic stack and why a whole sequence remains linear even when one operation removes many entries. HD2 combines search-tree key ordering with heap priority ordering, using rotations to preserve both. The important distinction is that random priorities support an expected logarithmic bound, not a deterministic worst-case guarantee. I can explain both the mechanism and the limits of each approach.

The Playbook provides evidence of transfer and communication. My audit-deadline problem adapts Heap 1's idea of tentatively selecting an item and undoing the most harmful choice, but first requires a justified deadline order. My robot-route problem adapts Stack Queue 1's balance summaries while adding reversed paths and a restriction that endpoints lie in different dock branches. These are not just new names for the original inputs: they require identifying which reasoning transfers and which conditions must be derived again. The accompanying reports, correctness comments and recorded explanations make that reasoning available for assessment.

Taken together, this work supports my HD self-assessment through implementation, analysis, proof and application. My claim is based on the work and explanations in the portfolio; it does not assume an unconfirmed assessment result or online judge outcome.

```{=typst}
#pagebreak()
```

## 2. Reflections on the unit

### Explaining my understanding in English

The main challenge for me was not the technical content itself. It was explaining my reasoning clearly in English to my tutor. Understanding an algorithm and communicating that understanding are different skills. I can follow the state changes in a program, but a tutor needs an explanation that makes the important assumptions and reasoning explicit, without having to reconstruct them from my code.

This matters particularly when two statements sound similar but mean different things. Saying that a stack operation is constant time is not the same as saying it is constant time amortised. Saying that a randomised tree is usually shallow does not give a worst-case height guarantee. My explanation needs to identify exactly which claim I am making and why it follows. Precise English is therefore part of the technical explanation, not just its presentation.

A useful structure for my explanations is: state the problem, describe the information being maintained, explain why an update preserves correctness, and then account for the cost. A small example can make the state visible, but it should lead into the general argument rather than replace it. This gives me a clearer way to discuss a solution with my tutor than translating each line of code into a sentence.

The Playbook makes this communication requirement especially clear. A listener first needs to understand the new problem's rules before an algorithm makes sense. For example, the robot-route problem must specify that reversing a journey reverses the checkpoint order, not the checkpoint actions. Leaving that detail implicit changes the problem. Designing a statement and recording an explanation therefore require the same care with assumptions as writing a correct program.

### What I take from the technical work

The most valuable connection across the unit is that a data structure is useful because of the information it preserves and the operations it makes cheap. A heap, stack or search tree is not an answer on its own. I need to explain what its entries represent, which ordering or invariant matters, and why that information is sufficient for the next decision.

I also see proof, testing and measurement as complementary forms of evidence. Tests can reveal an incorrect boundary condition or a broken update, but a collection of passing examples does not prove correctness for every input. A proof addresses the general reasoning, while timing measurements help check whether the observed growth agrees with the analysis. The portfolio's edge cases and recorded runs are useful because they exercise specific behaviours, not simply because they produce output.

Another lesson is to keep assumptions attached to conclusions. An ordinary BST's cost depends on its height. Hash-table performance depends on collision behaviour. A sorting heuristic depends on how well its estimate describes the input. Stating those conditions makes an explanation more accurate than presenting every favourable bound as unconditional.

### What I will improve next

My priority is to make spoken English explanations shorter and more structured. Before a tutor discussion, I will prepare a brief outline containing the goal, the invariant, one illustrative example and the complexity argument. I will practise explaining the idea without reading from the source code, then check whether I have justified the result rather than merely described the steps.

I also want to use questions more deliberately: if an explanation is unclear, I can ask which assumption or transition needs clarification instead of repeating the same description. For future algorithm work, I will continue to separate implementation, correctness and performance, while treating the ability to explain all three clearly as part of completing the work.
