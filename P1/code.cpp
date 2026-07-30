#include <iostream>
#include <vector>

int main() {
  int n = 0;
  if (!(std::cin >> n) || n < 0) {
    return 0;
  }

  std::vector<double> values(static_cast<std::size_t>(n));
  for (double &value : values) {
    std::cin >> value;
  }

  bool isStrictlyAscending = true;
  for (std::size_t i = 1, len = values.size(); i < len; i++) {
    if (values[i] <= values[i - 1]) {
      isStrictlyAscending = false;
      break;
    }
  }

  std::cout << (isStrictlyAscending ? "YES" : "NO") << '\n';
  return 0;
}
