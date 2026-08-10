#include <iostream>
#include <string>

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

  // Time complexity: O(n) in the worst case. It follows index / 100 links,
  // which grows linearly with the number of stored items.
  int get_index(int index) {
    Node *current = first;

    for (int i = 0; i < index / 100; i++) {
      current = current->next;
    }

    return current->values[index % 100];
  }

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
  std::string menu = "1. Append a new item\n2. Get value of an index\n3. Set value of an "
                     "index\n4. See the current size\n5. See the menu again\n6. Quit";
  int command = 5;

  while (command != 6) {
    switch (command) {
    case 1: {
      std::cout << "Enter the value to append:" << std::endl;
      int new_val;
      std::cin >> new_val;
      list.append(new_val);
      break;
    }
    case 2: {
      std::cout << "Enter the index:" << std::endl;
      int index;
      std::cin >> index;
      std::cout << "Value at index " << index << ": " << list.get_index(index) << std::endl;
      break;
    }
    case 3: {
      std::cout << "Enter the index:" << std::endl;
      int index;
      std::cin >> index;
      std::cout << "Enter the new value:" << std::endl;
      int new_value;
      std::cin >> new_value;
      list.set_index(index, new_value);
      break;
    }
    case 4:
      std::cout << "Current size: " << list.get_size() << std::endl;
      break;
    case 5:
      std::cout << menu << std::endl;
      break;
    default:
      break;
    }

    std::cout << "Enter command (1-6):" << std::endl;
    std::cin >> command;
  }

  return 0;
}
