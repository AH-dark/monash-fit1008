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
  // number of stored items.
  // The index is never checked against size, so asking for an index that does
  // not exist is undefined behaviour. An index needing a node past the last one
  // leaves current as nullptr and the program crashes, a negative index reads
  // before the start of the array, and an unused slot inside a node that already
  // exists quietly returns whatever value happens to be in that cell.
  int get_index(int index) {
    Node *current = first;

    for (int i = 0; i < index / 100; i++) {
      current = current->next;
    }

    return current->values[index % 100];
  }

  // Time complexity: O(1) in the best case, when index is below 100, because the
  // value sits in the first node and the loop body never runs. O(n) in the worst
  // case, since it follows index / 100 links, which grows linearly with the
  // number of stored items.
  // The index is never checked against size either, and writing is more damaging
  // than reading. An index needing a node past the last one crashes on a nullptr,
  // a negative index writes before the start of the array and corrupts memory the
  // list does not own, and an unused slot inside an existing node is filled while
  // size stays the same, so the list still reports the old number of items.
  void set_index(int index, int new_value) {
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
      cout << "Value at index " << index << ": " << list.get_index(index) << endl;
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
