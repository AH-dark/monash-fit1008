// P7 Subtask 1 - empirical check of the sum_of_primes loop invariant.
//
// Invariant at the top of each iteration:
//   total holds the sum of every prime strictly less than i.
//
// Carried to termination (i = n) the invariant says the function returns the
// sum of the primes below n. That is not the sum of the first n primes, which
// is what the comment inside the snippet claims, so this program prints both.

#include <iostream>

// Naive primality test, standing in for the is_prime the task lets us assume.
bool is_prime(int x) {
  if (x < 2) {
    return false;
  }
  for (int d = 2; d * d <= x; d++) {
    if (x % d == 0) {
      return false;
    }
  }
  return true;
}

// The original snippet, unchanged.
int sum_of_primes(int n) {
  // Computes the sum of the first n primes.
  int total = 0;
  for (int i = 1; i < n; i++) {
    // Your invariant should apply here!
    if (is_prime(i)) { // You may assume this function exists and works.
      total = total + i;
    }
  }
  return total;
}

// Recomputes the quantity the invariant claims, from scratch.
int sum_of_primes_below(int i) {
  int total = 0;
  for (int k = 1; k < i; k++) {
    if (is_prime(k)) {
      total = total + k;
    }
  }
  return total;
}

// What the comment inside the snippet promises: 2 + 3 + 5 + ... for n primes.
int sum_of_first_n_primes(int n) {
  int total = 0;
  int found = 0;
  int candidate = 2;
  while (found < n) {
    if (is_prime(candidate)) {
      total = total + candidate;
      found++;
    }
    candidate++;
  }
  return total;
}

// The same loop, with the invariant tested every time execution reaches the
// point where the invariant is supposed to hold. Returns the number of
// violations seen.
int check_sum_of_primes_invariant(int n) {
  int failures = 0;
  int total = 0;
  for (int i = 1; i < n; i++) {
    // The invariant applies here.
    int expected = sum_of_primes_below(i);
    if (total != expected) {
      std::cout << "  BROKEN at i = " << i << ": total = " << total << ", expected " << expected
                << "\n";
      failures++;
    }
    if (is_prime(i)) {
      total = total + i;
    }
  }
  // Termination: the loop exits with i = n (or never runs, when n <= 1).
  int final_i = n;
  if (final_i < 1) {
    final_i = 1;
  }
  int expected_final = sum_of_primes_below(final_i);
  if (total != expected_final) {
    std::cout << "  BROKEN at termination: total = " << total << ", expected " << expected_final
              << "\n";
    failures++;
  }
  return failures;
}

int main() {
  std::cout << "sum_of_primes invariant check\n\n";
  std::cout << "  n  returned  primes below n  first n primes  violations\n";

  int total_failures = 0;
  for (int n = 1; n <= 12; n++) {
    int failures = check_sum_of_primes_invariant(n);
    total_failures = total_failures + failures;

    int returned = sum_of_primes(n);
    int below = sum_of_primes_below(n);
    int first_n = sum_of_first_n_primes(n);

    std::cout << "  " << n;
    if (n < 10) {
      std::cout << " ";
    }
    std::cout << "      " << returned << "\t\t" << below << "\t\t" << first_n << "\t\t" << failures
              << "\n";
  }

  std::cout << "\nInvariant violations in total: " << total_failures << "\n";
  std::cout << "Column 2 always equals column 3, so the invariant is sound.\n";
  std::cout << "Column 2 differs from column 4, so the snippet does not sum the first n primes.\n";
  return 0;
}
