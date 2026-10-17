# Stack Queue 1

`solution.cpp` counts ordered pairs of distinct sequences whose concatenation
never has a negative balance and finishes at zero. `Idea` contributes +1;
all other tokens contribute -1.

## Implementation

- Read input in 64 KiB blocks with `fread`, without constructing token strings.
  Token recognition still requires an exact match with `Idea`.
- Track each sequence's final balance and minimum prefix balance.
- Count matching sequences as they arrive. Two balanced sequences contribute
  both orders; a positive and negative match contributes only the valid order.
- Bound the frequency arrays by `min(a, maximum sequence length)` and use `int`
  frequencies. Keep the answer in `long long` to avoid 32-bit overflow.

For B input bytes, n sequences, and K frequency buckets, time is O(B + n + K)
with O(n + K) auxiliary space and a fixed-size input buffer.
The original assumption that `a` bounds the required balance indices remains.

## Build

Run from this directory:

```sh
mkdir -p bin
/usr/bin/clang++ -std=c++17 -O2 -Wall -Wextra solution.cpp -o bin/solution
./bin/solution < input.txt
```

Verification covered an exhaustive corpus of all 255 binary sequences of
length 0 through 7, seeded random cases, buffer boundaries, whitespace, EOF,
exact token matching, and answers exceeding 32-bit range. Both the optimized
binary and AddressSanitizer/UndefinedBehaviorSanitizer build passed 54 datasets.
