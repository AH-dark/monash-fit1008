#include <iostream>

using namespace std;

// One entry on the monotonic stack: a gate, remembered by where it sits in the
// corridor and by the clearance level needed to open it.
struct GateNode {
  GateNode *next = nullptr;
  int index;
  int clearance;
};

// A monotonic stack of gates. Read from the bottom of the stack up to the top,
// the clearances are strictly decreasing, so the top always holds the weakest
// gate that could still stop somebody climbing up from further down.
struct MonotonicStack {
  GateNode *top = nullptr;

  bool is_empty() {
    return top == nullptr;
  }

  // Where the gate on top of the stack sits in the corridor.
  int top_index() {
    if (top == nullptr) {
      throw "Stack is empty";
    }
    return top->index;
  }

  void pop() {
    if (top == nullptr) {
      throw "Stack is empty";
    }
    GateNode *new_top = top->next;
    delete top;
    top = new_top;
  }

  // Throw away every gate on top that a clearance of threshold already opens.
  // Those gates can never stop anybody carrying that clearance, and whatever is
  // left underneath is strictly stronger, so the ordering still holds.
  void pop_opened_by(int threshold) {
    while (top != nullptr && top->clearance <= threshold) {
      pop();
    }
  }

  // The monotonic push. A plain stack would just add the new gate on top; this
  // one first discards every stacked gate no stronger than the arrival, because
  // a climber has to get through the new gate before reaching any of them. That
  // is what keeps the clearances decreasing from the bottom to the top.
  void push(int index, int clearance) {
    pop_opened_by(clearance);

    GateNode *new_node = new GateNode;
    new_node->index = index;
    new_node->clearance = clearance;
    new_node->next = top;
    top = new_node;
  }
};

int *solve(int n, int gates[], int keycards[]) {
  // Solve the reachability problem described in the spec.
  // n is the number of gates/keycards.
  // gates is the clearance level of each gate, read from top to bottom
  // keycards is the clearance level of each keycard, read from top to bottom
  // You should return an n length array where the ith index tells us how many
  // gates can be opened starting from room i.

  // In the example in the spec, the input would be:
  // n: 8
  // gates: [5, 2, 3, 2, 2, 3, 1, 2]
  // keycards: [1, 4, 1, 1, 3, 2, 0, 2]
  // And your function should return:
  // [0, 1, 0, 0, 4, 0, 0, 2]

  int *result = new int[n];

  MonotonicStack blockers;

  for (int i = 0; i < n; i++) {
    // Walking up from room i we collect every keycard on the way, so card i
    // retires every stacked gate that it opens.
    blockers.pop_opened_by(keycards[i]);

    // Gate i only survives if our own card cannot already open it. Pushing it
    // also hides any earlier gate no stronger than gate i, because we would
    // have to pass gate i first, and push takes care of that for us.
    if (gates[i] > keycards[i]) {
      blockers.push(i, gates[i]);
    }

    if (blockers.is_empty()) {
      // Nothing is left to stop us, so every gate above room i opens.
      result[i] = i + 1;
    } else {
      // We climb as far as the surviving gate closest to us, and stop below it.
      result[i] = i - blockers.top_index();
    }
  }

  // The sweep is over, so let go of the gates still held on the stack.
  while (!blockers.is_empty()) {
    blockers.pop();
  }

  return result;
}

int ontrack_test() {
  int n;
  int *gates;
  int *keycards;
  cout << "Enter n: " << endl;
  cin >> n;
  gates = new int[n];
  keycards = new int[n];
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
    delete[] gates;
    delete[] keycards;
    return 1;
  }

  int *result = solve(n, gates, keycards);
  for (int i = 0; i < n; i++) {
    cout << result[i] << " ";
  }
  cout << endl;
  delete[] gates;
  delete[] keycards;
  delete[] result;
  return 0;
}

int main(int argc, char **argv) {
  if (argc != 1) {
    return ontrack_test();
  }
  int n = 8;
  int *gates = new int[]{5, 2, 3, 2, 2, 3, 1, 2};
  int *keycards = new int[]{1, 4, 1, 1, 3, 2, 0, 2};
  int *result = solve(n, gates, keycards);
  for (int i = 0; i < n; i++) {
    cout << result[i] << " ";
  }
  cout << endl;
  delete[] gates;
  delete[] keycards;
  delete[] result;
  return 0;
}
