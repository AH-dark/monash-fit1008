#include <climits>
#include <iostream>

using namespace std;

struct RangeAnswer {
  int min_value;
  int max_value;
};

// Enable debugging the RangeAnswer object.
// This way, cerr << range_answer prints its minimum and maximum values.
ostream &operator<<(ostream &outs, const RangeAnswer &range_answer) {
  return outs << "[" << range_answer.min_value << ", " << range_answer.max_value << "]";
}

struct Node {
  int value;
  Node *left = nullptr;
  Node *right = nullptr;

  bool has_left() {
    return left != nullptr;
  }

  bool has_right() {
    return right != nullptr;
  }

  bool is_leaf() {
    return !has_left() && !has_right();
  }

  int node_count() {
    int count = 1;

    if (has_left()) {
      count += left->node_count();
    }
    if (has_right()) {
      count += right->node_count();
    }

    return count;
  }

  RangeAnswer value_range() {
    RangeAnswer answer = {value, value};

    if (has_left()) {
      RangeAnswer left_range = left->value_range();
      if (left_range.min_value < answer.min_value) {
        answer.min_value = left_range.min_value;
      }
      if (left_range.max_value > answer.max_value) {
        answer.max_value = left_range.max_value;
      }
    }

    if (has_right()) {
      RangeAnswer right_range = right->value_range();
      if (right_range.min_value < answer.min_value) {
        answer.min_value = right_range.min_value;
      }
      if (right_range.max_value > answer.max_value) {
        answer.max_value = right_range.max_value;
      }
    }

    return answer;
  }

  RangeAnswer stored_value_range = {INT_MAX, INT_MIN};
  int stored_node_count = 0;
};

struct BinarySearchTree {
  Node *root = nullptr;

  /// Return the node in the tree with this value. If there is no such node, return nullptr.
  Node *search(int value) {
    return _search_helper(root, value);
  }

  static Node *_search_helper(Node *current_node, int value) {
    if (current_node == nullptr) {
      return nullptr;
    }
    if (current_node->value == value) {
      return current_node;
    }

    if (value > current_node->value) {
      return _search_helper(current_node->right, value);
    }
    return _search_helper(current_node->left, value);
  }

  bool insert(int value) {
    if (root == nullptr) {
      root = new Node;
      initialise_node(root, value);
      return true;
    }

    bool inserted = _insert_helper(root, value);
    if (!inserted) {
      throw "Value already present in BST";
    }
    return true;
  }

  static bool _insert_helper(Node *current_node, int value) {
    if (current_node->value == value) {
      return false;
    }

    bool inserted;
    if (value > current_node->value) {
      if (current_node->right == nullptr) {
        current_node->right = new Node;
        initialise_node(current_node->right, value);
        inserted = true;
      } else {
        inserted = _insert_helper(current_node->right, value);
      }
    } else {
      if (current_node->left == nullptr) {
        current_node->left = new Node;
        initialise_node(current_node->left, value);
        inserted = true;
      } else {
        inserted = _insert_helper(current_node->left, value);
      }
    }

    if (inserted) {
      current_node->stored_node_count++;
      if (value < current_node->stored_value_range.min_value) {
        current_node->stored_value_range.min_value = value;
      }
      if (value > current_node->stored_value_range.max_value) {
        current_node->stored_value_range.max_value = value;
      }
    }

    return inserted;
  }

  static void initialise_node(Node *node, int value) {
    node->value = value;
    node->stored_value_range = {value, value};
    node->stored_node_count = 1;
  }

  int count_lt(int x) {
    int count = 0;
    Node *current_node = root;

    while (current_node != nullptr) {
      if (x <= current_node->value) {
        current_node = current_node->left;
      } else {
        count++;
        if (current_node->left != nullptr) {
          count += current_node->left->stored_node_count;
        }
        current_node = current_node->right;
      }
    }

    return count;
  }

  int count_range(int x, int y) {
    if (x > y) {
      return 0;
    }

    int count_lte_y = 0;
    Node *current_node = root;

    while (current_node != nullptr) {
      if (y < current_node->value) {
        current_node = current_node->left;
      } else {
        count_lte_y++;
        if (current_node->left != nullptr) {
          count_lte_y += current_node->left->stored_node_count;
        }
        current_node = current_node->right;
      }
    }

    return count_lte_y - count_lt(x);
  }
};

int main() {
  int command = 0;
  BinarySearchTree bst;
  Node *context_node = nullptr;
  string menu = "0. Show this menu\n1. Insert a value into bst\n2. Search for a node\n3. Call "
                "node_count\n4. Return stored_node_count\n5. Call value_range\n6. Return "
                "stored_value_range\n7. Call count_lt\n8. Call count_range\n9. Exit";
  int value;
  while (command != 9) {
    try {
      switch (command) {
      case 0:
        cout << menu << endl;
        break;
      case 1:
        cout << "Enter value to insert: " << endl;
        cin >> value;
        bst.insert(value);
        break;
      case 2:
        cout << "Enter value to search for: " << endl;
        cin >> value;
        context_node = bst.search(value);
        if (context_node) {
          cout << "Found node with " << context_node->value << endl;
        } else {
          cout << "Could not find node with value " << value << endl;
        }
        break;
      case 3:
        if (context_node) {
          cout << "Node count called as " << context_node->node_count() << endl;
        } else {
          throw "ERROR: Context node is null";
        }
        break;
      case 4:
        if (context_node) {
          cout << "Node count stored as " << context_node->stored_node_count << endl;
        } else {
          throw "ERROR: Context node is null";
        }
        break;
      case 5:
        if (context_node) {
          cout << "Value range called as " << context_node->value_range() << endl;
        } else {
          throw "ERROR: Context node is null";
        }
        break;
      case 6:
        if (context_node) {
          cout << "Value range stored as " << context_node->stored_value_range << endl;
        } else {
          throw "ERROR: Context node is null";
        }
        break;
      case 7:
        cout << "Enter upper bound: " << endl;
        cin >> value;
        cout << "Amount less than " << value << " is " << bst.count_lt(value) << endl;
        break;
      case 8: {
        cout << "Enter lower bound: " << endl;
        cin >> value;
        int upper_bound;
        cout << "Enter upper bound: " << endl;
        cin >> upper_bound;
        cout << "Number of nodes between " << value << " and " << upper_bound << " is "
             << bst.count_range(value, upper_bound) << endl;
        break;
      }
      default:
        break;
      }
    } catch (const char *msg) {
      cout << msg << endl;
    }

    cout << "Enter command (0-9): " << endl;
    if (!(cin >> command)) {
      cout << "ERROR: Could read next command" << endl;
      return 1;
    }
  }
  return 0;
}
