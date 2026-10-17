# Heap 1

Select as many values as possible, preserving their order, while keeping every
prefix sum non-negative.

`solution.cpp` uses standard C++17 and STL throughout: a min-heap built with
`std::priority_queue`, `std::vector`, and `std::greater`. Add each value to the
heap and running sum. If the sum becomes negative, remove the smallest selected
value. This restores feasibility while retaining the largest possible number
of values. The final heap size is the answer.

Time complexity is O(n log n), with O(n) auxiliary space. Sums use 64-bit integers.

```sh
mkdir -p bin
/usr/bin/clang++ -std=c++17 -O2 -Wall -Wextra solution.cpp -o bin/solution
./bin/solution < input.txt
```

I also wrote `solution.rs` because I genuinely love Rust—not just to chase
leaderboard times. Its zero-cost abstractions give the compiler room to produce
even faster native code, though actual performance depends on the workload and
compiler settings. It implements the same algorithm with `BinaryHeap<Reverse<i64>>`.
