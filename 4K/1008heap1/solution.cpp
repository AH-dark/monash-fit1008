#include <functional>
#include <iostream>
#include <queue>
#include <vector>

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
