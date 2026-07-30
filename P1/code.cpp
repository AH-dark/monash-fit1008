#include <iostream>
#include <vector>

bool is_strictly_ascending(const std::vector<double> &values) {
  for (std::size_t i = 1, len = values.size(); i < len; i++) {
    if (values[i] <= values[i - 1]) {
      return false;
    }
  }

  return true;
}

int main() {
  int n = 0;
  if (!(std::cin >> n) || n < 0) {
    return 0;
  }

  std::vector<double> values(static_cast<std::size_t>(n));
  for (double &value : values) {
    std::cin >> value;
  }

  bool isStrictlyAscending = is_strictly_ascending(values);

  std::cout << (isStrictlyAscending ? "YES" : "NO") << '\n';
  return 0;
}
