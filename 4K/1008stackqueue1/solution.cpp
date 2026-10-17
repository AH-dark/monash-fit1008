#include <iostream>
#include <string>
#include <vector>

int main() {
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  int n, a;
  std::cin >> n >> a;

  std::vector<int> len(n);
  int maxLength = 0;
  for (int i = 0; i < n; i++) {
    std::cin >> len[i];
    if (len[i] > maxLength) {
      maxLength = len[i];
    }
  }

  if (a > maxLength) {
    a = maxLength;
  }
  std::vector<long long> left(a + 1, 0);
  std::vector<long long> right(a + 1, 0);

  long long complete = 0;
  std::string moment;

  for (int i = 0; i < n; i++) {
    int balance = 0;
    int minPrefix = 0;

    for (int j = 0; j < len[i]; j++) {
      std::cin >> moment;

      if (moment == "Idea") {
        balance++;
      } else {
        balance--;
      }

      if (balance < minPrefix) {
        minPrefix = balance;
      }
    }

    // Already balanced
    if (balance == 0 && minPrefix == 0) {
      complete++;
    }
    // Can be the first question
    else if (balance > 0 && minPrefix == 0) {
      left[balance]++;
    }
    // Can be the second question
    else if (balance < 0 && minPrefix == balance) {
      right[-balance]++;
    }
  }

  long long ans = complete * (complete - 1);

  for (int k = 1; k <= a; k++) {
    ans += left[k] * right[k];
  }

  std::cout << ans << '\n';

  return 0;
}
