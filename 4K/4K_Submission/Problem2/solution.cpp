#include <iostream>
#include <string>
#include <vector>

// Correctness: let s be a question's total balance and m its minimum prefix,
// including the empty prefix. Distinct questions A then B form a valid pair
// exactly when m_A >= 0, s_A + s_B == 0, and s_A + m_B >= 0.
// Since m_A <= 0 and m_B <= s_B, this means m_A == 0 and m_B == s_B.
// A positive-total first question therefore matches precisely the second
// questions with opposite total and minimum prefix equal to their total.
// Zero-total questions can fill either role only if their minimum is zero.
// These conditions are sufficient too: neither half dips below zero and the
// final balance is zero. Bucket products count each positive/negative ordered
// pair once. complete * (complete - 1) counts distinct zero-total pairs,
// excluding self-pairs. All other questions are correctly discarded.
// For M moments and K = min(a, maximum length), time is O(M + n + K),
// with O(n + K) auxiliary space. Pair counts use 64-bit integers.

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
