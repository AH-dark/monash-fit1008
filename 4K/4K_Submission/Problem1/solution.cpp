#include <functional>
#include <iostream>
#include <queue>
#include <vector>

// Correctness: selected values retain their original order. Adding a value
// can only break the new last prefix. At a failure the new value is negative;
// deleting the smallest selected value restores at least the previous sum.
// Deleting a negative value cannot harm any earlier prefix.
// Every feasible solution must omit a value from this failing prefix. Let x
// be its smallest value. If an optimum keeps x but omits y, replace x with y.
// Earlier prefixes remain feasible subsets of the previously feasible prefix;
// the failing prefix is repaired by removing x. Later sums cannot decrease
// because y >= x. Thus an optimum exists agreeing with this deletion.
// Repeating this exchange justifies every deletion, so the final count is optimal.
// Time: O(n log n). Auxiliary space: O(n).

int main() {
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  int n;
  std::cin >> n;

  std::priority_queue<long long, std::vector<long long>, std::greater<long long>> pq;

  long long sum = 0;

  for (int i = 0; i < n; i++) {
    long long a;
    std::cin >> a;

    sum += a;
    pq.push(a);

    if (sum < 0) {
      sum -= pq.top();
      pq.pop();
    }
  }

  std::cout << pq.size() << '\n';

  return 0;
}
