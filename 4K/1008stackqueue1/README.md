# Stack Queue 1

`solution.cpp` is the reference implementation, using standard C++17 streams
and `std::vector` rather than specialised input routines.

Treat `Idea` as +1 and every other moment as −1. For each question, record its
final balance and minimum prefix balance:

- **Balanced:** both are zero; any two distinct balanced questions can be paired.
- **First only:** positive balance and minimum prefix zero.
- **Second only:** negative balance equal to the minimum prefix.

Match first and second questions with opposite balances. If there are `c`
balanced questions, the answer is `c * (c - 1) + sum(left[k] * right[k])`.
Other questions cannot participate in a valid concatenation.

For `M` moments and `K = min(a, maximum question length)`, time is
O(M + n + K), with O(n + K) auxiliary space. The answer uses 64-bit arithmetic.

```sh
mkdir -p bin
/usr/bin/clang++ -std=c++17 -O2 -Wall -Wextra solution.cpp -o bin/solution
./bin/solution < input.txt
```

`magic.rs` is a separate speed-focused experiment. Someone used C to chase
leaderboard times, so naturally I had to retaliate with Rust—strictly in jest.
