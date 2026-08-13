// P7 Subtask 1 - empirical check of the shaker_sort loop invariant.
//
// Invariant at the top of each iteration:
//   j = n-1-i;
//   arr[0]..arr[i-1] hold the i smallest values of the original array in
//     ascending order;
//   arr[j+1]..arr[n-1] hold the i largest values in ascending order;
//   arr[i]..arr[j] hold the rest in any order, none smaller than any value in
//     the prefix and none larger than any value in the suffix;
//   and arr is a permutation of the original array.

#include <iostream>

const int MAX_N = 64;

void swap(int &a, int &b) {
  int temp = a;
  a = b;
  b = temp;
}

// Returns the index of the smallest value in arr[from]..arr[n-1].
int smallest_item_index(int arr[], int n, int from) {
  int best = from;
  for (int k = from + 1; k < n; k++) {
    if (arr[k] < arr[best]) {
      best = k;
    }
  }
  return best;
}

// Returns the index of the largest value in arr[0]..arr[upto].
int largest_item_index(int arr[], int n, int upto) {
  if (upto > n - 1) {
    upto = n - 1; // Stay inside the array.
  }
  int best = 0;
  for (int k = 1; k <= upto; k++) {
    if (arr[k] > arr[best]) {
      best = k;
    }
  }
  return best;
}

// The original snippet, unchanged.
void shaker_sort(int arr[], int n) {
  // Sorts the list of arr.
  // The length of arr is n.
  int i = 0;
  int j = n - 1;
  while (i < j) {
    // Your invariant should apply here!
    // Selects the index of the smallest item from arr[i:n]
    int small = smallest_item_index(arr, n, i);
    swap(arr[i], arr[small]);
    // Selects the index of the largest item from arr[0:j+1]
    int large = largest_item_index(arr, n, j);
    swap(arr[j], arr[large]);
    i++;
    j--;
  }
}

void copy_array(int source[], int destination[], int n) {
  for (int k = 0; k < n; k++) {
    destination[k] = source[k];
  }
}

void print_array(int arr[], int n) {
  std::cout << "[";
  for (int k = 0; k < n; k++) {
    if (k > 0) {
      std::cout << ", ";
    }
    std::cout << arr[k];
  }
  std::cout << "]";
}

bool is_ascending(int arr[], int low, int high) {
  for (int k = low + 1; k <= high; k++) {
    if (arr[k - 1] > arr[k]) {
      return false;
    }
  }
  return true;
}

// Checks that arr still contains exactly the values of original, counting
// duplicates, by matching each value off against an unused partner.
bool is_permutation_of(int arr[], int original[], int n) {
  if (n > MAX_N) {
    return false;
  }
  bool used[MAX_N];
  for (int k = 0; k < n; k++) {
    used[k] = false;
  }
  for (int a = 0; a < n; a++) {
    bool found = false;
    for (int b = 0; b < n; b++) {
      if (!found && !used[b] && original[b] == arr[a]) {
        used[b] = true;
        found = true;
      }
    }
    if (!found) {
      return false;
    }
  }
  return true;
}

// Tests every clause of the invariant. Returns the number of violations.
int check_shaker_invariant(int arr[], int n, int i, int j, int original[]) {
  int failures = 0;

  if (j != n - 1 - i) {
    std::cout << "  BROKEN at i = " << i << ": j = " << j << ", expected " << n - 1 - i << "\n";
    failures++;
  }

  // The sorted prefix arr[0]..arr[i-1] must be ascending, and must hold the i
  // smallest values, so no value in it may exceed a value still unplaced.
  if (!is_ascending(arr, 0, i - 1)) {
    std::cout << "  BROKEN at i = " << i << ": prefix is not ascending\n";
    failures++;
  }
  for (int a = 0; a < i; a++) {
    for (int b = i; b < n; b++) {
      if (arr[a] > arr[b]) {
        std::cout << "  BROKEN at i = " << i << ": prefix value " << arr[a] << " exceeds " << arr[b]
                  << "\n";
        failures++;
      }
    }
  }

  // The sorted suffix arr[j+1]..arr[n-1] must be ascending, and must hold the
  // largest values, so no value in it may be below a value still unplaced.
  if (!is_ascending(arr, j + 1, n - 1)) {
    std::cout << "  BROKEN at i = " << i << ": suffix is not ascending\n";
    failures++;
  }
  for (int a = j + 1; a < n; a++) {
    for (int b = 0; b <= j; b++) {
      if (arr[a] < arr[b]) {
        std::cout << "  BROKEN at i = " << i << ": suffix value " << arr[a] << " is below "
                  << arr[b] << "\n";
        failures++;
      }
    }
  }

  if (!is_permutation_of(arr, original, n)) {
    std::cout << "  BROKEN at i = " << i << ": array is no longer a permutation\n";
    failures++;
  }

  return failures;
}

// The same loop, with the invariant tested every time execution reaches the
// point where the invariant is supposed to hold.
int check_shaker_sort(int arr[], int n, int original[]) {
  int failures = 0;
  int i = 0;
  int j = n - 1;
  while (i < j) {
    // The invariant applies here.
    failures = failures + check_shaker_invariant(arr, n, i, j, original);
    int small = smallest_item_index(arr, n, i);
    swap(arr[i], arr[small]);
    int large = largest_item_index(arr, n, j);
    swap(arr[j], arr[large]);
    i++;
    j--;
  }
  // Termination: i >= j, so at most one value sits between the sorted prefix
  // and the sorted suffix, and the invariant already bounds it on both sides.
  if (!is_ascending(arr, 0, n - 1)) {
    std::cout << "  BROKEN at termination: array is not sorted\n";
    failures++;
  }
  if (!is_permutation_of(arr, original, n)) {
    std::cout << "  BROKEN at termination: array is not a permutation\n";
    failures++;
  }
  return failures;
}

void run_case(const char *name, int input[], int n) {
  int original[MAX_N];
  int working[MAX_N];
  copy_array(input, original, n);
  copy_array(input, working, n);

  std::cout << name << " (n = " << n << ")\n  input  ";
  print_array(original, n);
  std::cout << "\n";

  int failures = check_shaker_sort(working, n, original);

  std::cout << "  sorted ";
  print_array(working, n);
  std::cout << "\n";

  // The untouched snippet must produce the same result as the checked copy.
  int plain[MAX_N];
  copy_array(input, plain, n);
  shaker_sort(plain, n);
  for (int k = 0; k < n; k++) {
    if (plain[k] != working[k]) {
      std::cout << "  BROKEN: shaker_sort disagrees with the checked copy\n";
      failures++;
    }
  }

  std::cout << "  invariant violations: " << failures << "\n\n";
}

int main() {
  std::cout << "shaker_sort invariant check\n\n";

  int reversed[5] = {5, 4, 3, 2, 1};
  run_case("descending", reversed, 5);

  int sorted[5] = {1, 2, 3, 4, 5};
  run_case("already ascending", sorted, 5);

  int duplicates[5] = {3, 1, 3, 2, 1};
  run_case("duplicated values", duplicates, 5);

  int identical[4] = {7, 7, 7, 7};
  run_case("all values equal", identical, 4);

  int even_length[6] = {9, 2, 8, 1, 7, 3};
  run_case("even length", even_length, 6);

  int negatives[5] = {-1, -5, 3, 0, -2};
  run_case("negative values", negatives, 5);

  int single[1] = {4};
  run_case("one value", single, 1);

  int empty[1] = {4};
  run_case("empty array", empty, 0);

  std::cout << "Done.\n";
  return 0;
}
