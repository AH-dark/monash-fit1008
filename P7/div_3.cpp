// P7 Subtask 1 and 2 - empirical check of the div_3 loop invariant.
//
// Invariant at the top of each iteration (line 6 of the snippet):
//   count holds the number of values divisible by 3 among the first i values
//   of arr, that is arr[0] to arr[i-1].

#include <iostream>

// The original snippet, unchanged.
int div_3(int arr[], int n) {
  // Counts the number of values in the array that are divisible by 3.
  // The length of arr is n.
  int count = 0;
  for (int i = 0; i < n; i++) {
    // Your invariant should apply here!
    if (arr[i] % 3 == 0) {
      count++;
    }
  }
  return count;
}

// Recomputes the quantity the invariant claims, from scratch. The check must
// not reuse the running count, otherwise it would only compare the loop with
// itself.
int count_divisible_in_prefix(int arr[], int prefix_length) {
  int total = 0;
  for (int k = 0; k < prefix_length; k++) {
    if (arr[k] % 3 == 0) {
      total++;
    }
  }
  return total;
}

// The same loop, with the invariant tested every time execution reaches the
// point where the invariant is supposed to hold. Returns the number of
// violations seen.
int check_div_3_invariant(int arr[], int n) {
  int failures = 0;
  int count = 0;
  for (int i = 0; i < n; i++) {
    // The invariant applies here.
    int expected = count_divisible_in_prefix(arr, i);
    if (count != expected) {
      std::cout << "  BROKEN at i = " << i << ": count = " << count << ", expected " << expected
                << "\n";
      failures++;
    }
    if (arr[i] % 3 == 0) {
      count++;
    }
  }
  // Termination: the loop exits with i = n, so the invariant now claims count
  // is the number of divisible values in the whole array.
  int expected_final = count_divisible_in_prefix(arr, n);
  if (count != expected_final) {
    std::cout << "  BROKEN at termination: count = " << count << ", expected " << expected_final
              << "\n";
    failures++;
  }
  return failures;
}

void run_case(const char *name, int arr[], int n, int expected) {
  std::cout << name << " (n = " << n << ")\n";
  int failures = check_div_3_invariant(arr, n);
  int result = div_3(arr, n);
  std::cout << "  div_3 = " << result << ", expected " << expected;
  if (result != expected) {
    std::cout << "  <-- WRONG";
    failures++;
  }
  std::cout << "\n  invariant violations: " << failures << "\n\n";
}

int main() {
  std::cout << "div_3 invariant check\n\n";

  int mixed[8] = {3, 4, 9, 1, 0, -6, 7, 12};
  run_case("mixed values, including 0 and a negative", mixed, 8, 5);

  int none[5] = {1, 2, 4, 5, 7};
  run_case("no multiples of 3", none, 5, 0);

  int all[4] = {3, -3, 33, 300};
  run_case("every value a multiple of 3", all, 4, 4);

  int single[1] = {6};
  run_case("one value", single, 1, 1);

  // n = 0 is the initialisation step on its own: the body never runs.
  int empty[1] = {6};
  run_case("empty array", empty, 0, 0);

  std::cout << "Done.\n";
  return 0;
}
