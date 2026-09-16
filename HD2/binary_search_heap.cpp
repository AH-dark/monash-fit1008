#include <iostream>
#include <random>
#include <string>

using namespace std;

template <typename T> struct Node {
  int key;
  T value;
  int priority;
  Node<T> *left = nullptr;
  Node<T> *right = nullptr;
  Node<T> *parent = nullptr;

  inline static mt19937 gen{random_device{}()};

  Node(int k, T v, int p = -1) : key{k}, value{v} {
    // randomly assign a priority if one is not provided
    priority = (p >= 0) ? p : uniform_int_distribution<int>(1, 10000)(gen);
  }

  bool has_left() {
    // if left is something other than null, that means there is a child
    return left != nullptr;
  }

  bool has_right() {
    return right != nullptr;
  }

  bool has_parent() {
    return parent != nullptr;
  }

  bool is_leaf() {
    // If it doesn't have a left child and it doesn't have a right child, it
    // must be a leaf node.
    return !has_left() && !has_right();
  }
};

// BST-based Treap (Binary Search Tree with heap-ordered priorities)
template <typename T> struct BinarySearchTree {
  Node<T> *root = nullptr;

  /// Return the node in the tree with this value. If there is no such node, return nullptr.
  Node<T> *search(int key) {
    return _search_helper(root, key);
  }

  Node<T> *_search_helper(Node<T> *current_node, int key) {
    // Nothing is rotated here. Searching changes no key and no priority, so the
    // tree is already in the shape we need and one comparison per level is enough.
    if (current_node == nullptr) {
      return nullptr;
    }
    if (current_node->key == key) {
      return current_node;
    }
    if (key < current_node->key) {
      return _search_helper(current_node->left, key);
    }
    return _search_helper(current_node->right, key);
  }

  void insert(int key, T value, int priority = -1) {
    Node<T> *val = new Node<T>(key, value, priority);
    // First, if the tree is empty, just make this the root node
    if (root == nullptr) {
      root = val;
      return;
    }
    // Again, I need a helper function to handle my recursion input
    return _insert_helper(root, val);
  }

  void _insert_helper(Node<T> *current_node, Node<T> *inserting) {
    // Step one: place the node as a leaf, exactly like an ordinary BST insert,
    // ignoring priorities completely. There is only one spot where it can go.
    if (inserting->key > current_node->key) {
      if (current_node->has_right()) {
        return _insert_helper(current_node->right, inserting);
      }
      current_node->right = inserting;
    } else {
      if (current_node->has_left()) {
        return _insert_helper(current_node->left, inserting);
      }
      current_node->left = inserting;
    }
    inserting->parent = current_node;

    // Step two: the new leaf may carry a bigger priority than its parent, which
    // breaks the heap property on that one edge. Rotating the leaf above its
    // parent repairs it without disturbing the key ordering, so we keep rising
    // until the priority above us is finally larger.
    _rise(inserting);
  }

  // Lift a node one level at a time for as long as it outranks its parent. Every
  // step is a single rotation, so this costs at most one rotation per level.
  void _rise(Node<T> *node) {
    while (node->has_parent() && node->priority > node->parent->priority) {
      if (node->parent->left == node) {
        _rotate_right(node->parent);
      } else {
        _rotate_left(node->parent);
      }
    }
  }

  // Hang replacement wherever node currently hangs: same side of the same parent,
  // or at the root of the tree when node was the root.
  void _replace_in_parent(Node<T> *node, Node<T> *replacement) {
    if (replacement != nullptr) {
      replacement->parent = node->parent;
    }
    if (!node->has_parent()) {
      root = replacement;
    } else if (node->parent->left == node) {
      node->parent->left = replacement;
    } else {
      node->parent->right = replacement;
    }
  }

  // The right child takes its parent's place and the parent becomes its left
  // child. Keys stay sorted because the child's old left subtree holds exactly
  // the keys that belong between the two nodes.
  void _rotate_left(Node<T> *node) {
    Node<T> *child = node->right;
    node->right = child->left;
    if (node->has_right()) {
      node->right->parent = node;
    }
    _replace_in_parent(node, child);
    child->left = node;
    node->parent = child;
  }

  // The mirror image: the left child rises and the parent becomes its right child.
  void _rotate_right(Node<T> *node) {
    Node<T> *child = node->left;
    node->left = child->right;
    if (node->has_left()) {
      node->left->parent = node;
    }
    _replace_in_parent(node, child);
    child->right = node;
    node->parent = child;
  }

  void remove(int key) {
    return _remove_helper(root, key);
  }

  void _remove_helper(Node<T> *current_node, int key) {
    if (current_node == nullptr) {
      // The key was never in the tree, so there is nothing to take out.
      return;
    }
    if (key < current_node->key) {
      return _remove_helper(current_node->left, key);
    }
    if (key > current_node->key) {
      return _remove_helper(current_node->right, key);
    }

    // Found it. A node with two children cannot simply be unhooked, so we treat
    // this node as if its priority had dropped below everybody else's and let it
    // sink. Rotating the child with the larger priority above it keeps both the
    // key order and the heap order, and pushes the doomed node one level down.
    while (current_node->has_left() && current_node->has_right()) {
      if (current_node->left->priority > current_node->right->priority) {
        _rotate_right(current_node);
      } else {
        _rotate_left(current_node);
      }
    }

    // Now it has at most one child, which is the easy case: that child (or
    // nothing at all) simply moves up into its place.
    Node<T> *child = current_node->left;
    if (child == nullptr) {
      child = current_node->right;
    }
    _replace_in_parent(current_node, child);
    delete current_node;
  }

  void update(int key, T value) {
    Node<T> *node = search(key);
    if (node)
      node->value = value;
    else
      insert(key, value);
  }
};

int main() {
  // Ontrack tests, do not change
  BinarySearchTree<string> bst;
  Node<string> *context_node = nullptr;
  string menu = "0. Show this menu\n1. Insert a key\n2. Update a key\n3. Search for a key\n4. "
                "Remove a key\n5. Exit";
  int command = 0;
  while (command != 5) {
    if (command == 0) {
      cout << menu << endl;
    } else if (command == 1) {
      // insert
      int key;
      string value;
      int priority;
      cout << "Enter key, value, priority: " << endl;
      cin >> key;
      cin >> value;
      cin >> priority;
      bst.insert(key, value, priority);
    } else if (command == 2) {
      // update
      int key;
      string value;
      cout << "Enter key, value: " << endl;
      cin >> key;
      cin >> value;
      bst.update(key, value);
    } else if (command == 3) {
      // search
      cout << "Enter key to search: " << endl;
      int key;
      cin >> key;
      context_node = bst.search(key);
      if (context_node) {
        cout << "Found node (" << context_node->key << ", " << context_node->value << ", "
             << context_node->priority << ")" << endl;
        cout << "Parent: "
             << (context_node->parent ? to_string(context_node->parent->key) : "nullptr")
             << " Left: " << (context_node->left ? to_string(context_node->left->key) : "nullptr")
             << " Right: "
             << (context_node->right ? to_string(context_node->right->key) : "nullptr") << endl;
      } else
        cout << "Could not find node with key: " << key << endl;
    } else if (command == 4) {
      // remove
      cout << "Enter key to remove: " << endl;
      int key;
      cin >> key;
      bst.remove(key);
    }
    cout << "Enter command (0-5)" << endl;
    if (!(cin >> command)) {
      cout << "ERROR: could not read command" << endl;
      return 1;
    }
  }
  return 0;
}
