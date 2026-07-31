#include <iostream>

using namespace std;

bool is_strictly_ascending(const double values[], int count) {
  for (int i = 1; i < count; i++) {
    if (values[i] <= values[i - 1]) {
      return false;
    }
  }

  return true;
}

int main() {
  int n = 0;
  if (!(cin >> n) || n < 0) {
    return 0;
  }

  double values[n];
  for (int i = 0; i < n; i++) {
    cin >> values[i];
  }

  bool isStrictlyAscending = is_strictly_ascending(values, n);

  cout << (isStrictlyAscending ? "YES" : "NO") << '\n';
  return 0;
}
