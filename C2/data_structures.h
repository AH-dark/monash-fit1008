#pragma once

template <typename T> struct ListNode {
  T item;
  ListNode<T> *next = nullptr;
};

template <typename T> struct LinkedList {
  ListNode<T> *first_node = nullptr;
  ListNode<T> *last_node = nullptr;
  int size = 0;

  ~LinkedList() {
    while (first_node != nullptr) {
      ListNode<T> *old_first = first_node;
      first_node = first_node->next;
      delete old_first;
    }
  }

  void append(T item) {
    ListNode<T> *new_node = new ListNode<T>;
    new_node->item = item;

    if (first_node == nullptr) {
      first_node = new_node;
    } else {
      last_node->next = new_node;
    }

    last_node = new_node;
    size = size + 1;
  }
};

template <typename T> struct SearchTreeNode {
  T item;
  bool active;
  bool subtree_has_active;
  SearchTreeNode<T> *left;
  SearchTreeNode<T> *right;

  SearchTreeNode(T new_item) {
    item = new_item;
    active = true;
    subtree_has_active = true;
    left = nullptr;
    right = nullptr;
  }
};

template <typename T> struct BalancedSearchTree {
  SearchTreeNode<T> *root;

  BalancedSearchTree(T sorted_items[], int size) {
    root = build_tree(sorted_items, 0, size - 1);
  }

  ~BalancedSearchTree() {
    delete_tree(root);
  }

  SearchTreeNode<T> *build_tree(T items[], int left, int right) {
    if (left > right) {
      return nullptr;
    }

    int middle = left + (right - left) / 2;
    SearchTreeNode<T> *node = new SearchTreeNode<T>(items[middle]);
    node->left = build_tree(items, left, middle - 1);
    node->right = build_tree(items, middle + 1, right);
    return node;
  }

  void delete_tree(SearchTreeNode<T> *node) {
    if (node == nullptr) {
      return;
    }

    delete_tree(node->left);
    delete_tree(node->right);
    delete node;
  }

  bool remove(T item) {
    return remove_from_node(root, item);
  }

  bool remove_from_node(SearchTreeNode<T> *node, T item) {
    if (node == nullptr) {
      return false;
    }

    bool found;
    if (item < node->item) {
      found = remove_from_node(node->left, item);
    } else if (node->item < item) {
      found = remove_from_node(node->right, item);
    } else {
      node->active = false;
      found = true;
    }

    bool left_has_active = node->left != nullptr && node->left->subtree_has_active;
    bool right_has_active = node->right != nullptr && node->right->subtree_has_active;
    node->subtree_has_active = node->active || left_has_active || right_has_active;
    return found;
  }

  T *least_greater_than(T item) {
    return least_greater_than_node(root, item);
  }

  T *least_greater_than_node(SearchTreeNode<T> *node, T item) {
    if (node == nullptr || !node->subtree_has_active) {
      return nullptr;
    }

    if (item < node->item) {
      T *left_result = least_greater_than_node(node->left, item);
      if (left_result != nullptr) {
        return left_result;
      }
      if (node->active) {
        return &node->item;
      }
      return least_greater_than_node(node->right, item);
    }

    return least_greater_than_node(node->right, item);
  }
};
