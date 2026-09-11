#include <iostream>
#include <stack>
#include <vector>

using namespace std;

vector<int> solve(int n, const vector<int> &gates, const vector<int> &keycards) {
  // Solve the reachability problem described in the spec.
  // n is the number of gates/keycards.
  // gates is the clearance level of each gate, read from top to bottom
  // keycards is the clearance level of each keycard, read from top to bottom
  // Returns an n length vector where the ith index tells us how many gates
  // can be opened starting from room i.

  // In the example in the spec, the input would be:
  // n: 8
  // gates: [5, 2, 3, 2, 2, 3, 1, 2]
  // keycards: [1, 4, 1, 1, 3, 2, 0, 2]
  // And this function returns:
  // [0, 1, 0, 0, 4, 0, 0, 2]

  vector<int> result(n);

  // Monotonic stack of gate indices. Reading it from the bottom to the top, the
  // gate clearances are strictly decreasing, so the top always holds the lowest
  // gate that could still stop somebody climbing up from further down.
  stack<int> blockers;

  for (int i = 0; i < n; i++) {
    // Walking up from room i we collect every keycard on the way, so a gate can
    // only ever stop us if its clearance beats every card below it. Card i opens
    // (and therefore retires) every weaker gate above it, and gate i itself hides
    // any earlier gate that is no stronger than it is, because we must pass gate i
    // first. Both cases remove the same thing from the top of the stack, so one
    // threshold covers them.
    int threshold = keycards[i];
    if (gates[i] > threshold) {
      threshold = gates[i];
    }

    while (!blockers.empty() && gates[blockers.top()] <= threshold) {
      blockers.pop();
    }

    // Gate i only survives if our own card cannot already open it.
    if (gates[i] > keycards[i]) {
      blockers.push(i);
    }

    if (blockers.empty()) {
      // Nothing is left to stop us, so every gate above room i opens.
      result[i] = i + 1;
    } else {
      // We climb until the surviving gate closest to us, and stop below it.
      result[i] = i - blockers.top();
    }
  }

  return result;
}

int main() {
  int n = 0;
  cout << "Enter n: " << endl;
  cin >> n;
  if (!cin || n < 0) {
    cout << "ERROR: could not read input data" << endl;
    return 1;
  }

  vector<int> gates(n);
  vector<int> keycards(n);
  cout << "Enter gates: " << endl;
  for (int i = 0; i < n; i++) {
    cin >> gates[i];
  }
  cout << "Enter keycards: " << endl;
  for (int i = 0; i < n; i++) {
    cin >> keycards[i];
  }
  if (!cin) {
    cout << "ERROR: could not read input data" << endl;
    return 1;
  }

  vector<int> result = solve(n, gates, keycards);
  for (int i = 0; i < n; i++) {
    cout << result[i] << " ";
  }
  cout << endl;
  return 0;
}
