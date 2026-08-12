#include <iostream>
#include <string>

using namespace std;

struct Node {
  int values[100];
  Node *next;

  Node() {
    next = nullptr;
  }
};

struct PointingLinkedArrays {
  Node *first;
  Node *last;
  int size;

  PointingLinkedArrays() {
    first = nullptr;
    last = nullptr;
    size = 0;
  }

  ~PointingLinkedArrays() {
    while (first != nullptr) {
      Node *old_first = first;
      first = first->next;
      delete old_first;
    }
  }

  int get_size() {
    return size;
  }

  // Time complexity: O(1). It only compares the index against size.
  bool index_exists(int index) {
    return index >= 0 && index < size;
  }

  // Time complexity: O(1). The last pointer goes directly to the final node,
  // and creating a new fixed-size node also takes constant time.
  void append(int value) {
    if (size % 100 == 0) {
      Node *new_node = new Node;

      if (first == nullptr) {
        first = new_node;
      } else {
        last->next = new_node;
      }

      last = new_node;
    }

    last->values[size % 100] = value;
    size = size + 1;
  }

  // Time complexity: O(1) in the best case, when index is below 100, because the
  // value sits in the first node and the loop body never runs. O(n) in the worst
  // case, since it follows index / 100 links, which grows linearly with the
  // number of stored items. The bounds check is O(1) and does not change either.
  // An index that does not exist is rejected before any link is followed, so the
  // walk can never run off the end of the list. -1 is returned as an error
  // marker, so a caller that needs to tell it apart from a stored -1 should ask
  // index_exists first.
  int get_index(int index) {
    if (!index_exists(index)) {
      cout << "Error: index " << index << " does not exist." << endl;
      return -1;
    }

    Node *current = first;

    for (int i = 0; i < index / 100; i++) {
      current = current->next;
    }

    return current->values[index % 100];
  }

  // Time complexity: O(1) in the best case, when index is below 100, because the
  // value sits in the first node and the loop body never runs. O(n) in the worst
  // case, since it follows index / 100 links, which grows linearly with the
  // number of stored items. The bounds check is O(1) and does not change either.
  // An index that does not exist is rejected before any link is followed, so the
  // list can never write into memory it does not own and no stored value is left
  // outside the range that size reports.
  void set_index(int index, int new_value) {
    if (!index_exists(index)) {
      cout << "Error: index " << index << " does not exist." << endl;
      return;
    }

    Node *current = first;

    for (int i = 0; i < index / 100; i++) {
      current = current->next;
    }

    current->values[index % 100] = new_value;
  }
};

int main() {
  PointingLinkedArrays list;
  string menu = "1. Append a new item\n2. Get value of an index\n3. Set value of an "
                "index\n4. See the current size\n5. See the menu again\n6. Quit";
  int command = 5;

  while (command != 6) {
    switch (command) {
    case 1: {
      cout << "Enter the value to append:" << endl;
      int new_val;
      cin >> new_val;
      list.append(new_val);
      break;
    }
    case 2: {
      cout << "Enter the index:" << endl;
      int index;
      cin >> index;
      if (list.index_exists(index)) {
        cout << "Value at index " << index << ": " << list.get_index(index) << endl;
      } else {
        cout << "Error: index " << index << " does not exist." << endl;
      }
      break;
    }
    case 3: {
      cout << "Enter the index:" << endl;
      int index;
      cin >> index;
      cout << "Enter the new value:" << endl;
      int new_value;
      cin >> new_value;
      list.set_index(index, new_value);
      break;
    }
    case 4:
      cout << "Current size: " << list.get_size() << endl;
      break;
    case 5:
      cout << menu << endl;
      break;
    default:
      break;
    }

    cout << "Enter command (1-6):" << endl;
    cin >> command;
  }

  return 0;
}
