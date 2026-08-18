#include <iostream>
#include <string>

using namespace std;

template <typename T> struct Node {
  T item;
  Node<T> *next = nullptr;
};

template <typename T> struct LinkedList {
  Node<T> *first_node = nullptr;

  // The last node as well, so append does not have to walk the whole chain to
  // find the end. append is the only method that changes the chain, so keeping
  // this pointer and size up to date there is enough.
  Node<T> *last_node = nullptr;

  int size = 0;

  // The nodes were made with new, so the list has to give that memory back.
  ~LinkedList() {
    while (first_node != nullptr) {
      Node<T> *old_first = first_node;
      first_node = first_node->next;
      delete old_first;
    }
    last_node = nullptr;
    size = 0;
  }

  // Time complexity: O(1).
  bool index_exists(int index) {
    return index >= 0 && index < size;
  }

  // Time complexity: O(1). The new node is joined straight onto last_node.
  void append(T item) {
    Node<T> *new_node = new Node<T>;
    new_node->item = item;

    if (first_node == nullptr) {
      // First item, so it is both the start and the end of the list.
      first_node = new_node;
    } else {
      last_node->next = new_node;
    }

    last_node = new_node;
    size = size + 1;
  }

  // Returns the node sitting at index, or nullptr when that index does not
  // exist. The bounds check happens before any link is followed, so the walk
  // can never run off the end of the chain.
  //
  // Time complexity: O(1) in the best case (index 0), O(n) in the worst case
  // (the last index), because it follows one link per index.
  Node<T> *get_node_at_index(int index) {
    if (!index_exists(index)) {
      cout << "Error: index " << index << " does not exist." << endl;
      return nullptr;
    }

    Node<T> *current = first_node;
    for (int i = 0; i < index; i++) {
      current = current->next;
    }

    return current;
  }

  // Replaces the item held at index. An index that does not exist is reported
  // and nothing is changed.
  //
  // Time complexity: same as get_node_at_index, O(1) best and O(n) worst,
  // since finding the node is all the work.
  void set_index(int index, T new_item) {
    Node<T> *node = get_node_at_index(index);
    if (node == nullptr) {
      return;
    }

    node->item = new_item;
  }

  // Only compiles for types that can be printed with '<<'.
  void display() {
    cout << "[";
    Node<T> *current = first_node;
    while (current != nullptr) {
      cout << current->item;
      if (current->next != nullptr) {
        cout << ", ";
      }
      current = current->next;
    }
    cout << "]" << endl;
  }
};

// ---------------------------------------------------------------------------
// Testing helpers
// ---------------------------------------------------------------------------

int checks_run = 0;
int checks_failed = 0;

void check(bool condition, const string &name) {
  checks_run = checks_run + 1;
  if (condition) {
    cout << "  PASS  " << name << endl;
  } else {
    cout << "  FAIL  " << name << endl;
    checks_failed = checks_failed + 1;
  }
}

// A type with no comparison operators and no '<<', to show the list really
// does not ask anything of the type it stores.
struct Point {
  int x;
  int y;
};

// ---------------------------------------------------------------------------
// Tests
// ---------------------------------------------------------------------------

// The test from the scaffold, with <int> added because the list is generic now.
void test_scaffold() {
  LinkedList<int> list;
  list.append(10);
  list.append(20);
  list.append(30);

  cout << "  Linked List: ";
  list.display();

  list.set_index(1, 25);
  cout << "  Linked List after setting index 1 to 25: ";
  list.display();

  cout << "  Item at index 2: " << list.get_node_at_index(2)->item << endl;

  check(list.size == 3, "the list holds 3 items");
  check(list.get_node_at_index(0)->item == 10, "index 0 holds 10");
  check(list.get_node_at_index(1)->item == 25, "index 1 holds 25 after set_index");
  check(list.get_node_at_index(2)->item == 30, "index 2 holds 30");
}

void test_empty_list() {
  LinkedList<int> list;

  cout << "  empty list:  ";
  list.display();

  check(list.size == 0, "a new list is empty");
  check(list.first_node == nullptr, "a new list has no first node");
  check(!list.index_exists(0), "index 0 does not exist in an empty list");

  // Every one of these prints an error and must not touch memory it does not
  // own; the important part is that they come back instead of crashing.
  check(list.get_node_at_index(0) == nullptr, "get_node_at_index(0) on an empty list is nullptr");
  list.set_index(0, 99);
  check(list.size == 0, "set_index on an empty list changed nothing");

  // The list still works normally afterwards.
  list.append(7);
  check(list.size == 1 && list.get_node_at_index(0)->item == 7, "appending after the errors works");
}

void test_out_of_range_indexes() {
  LinkedList<int> list;
  list.append(1);
  list.append(2);
  list.append(3);

  check(list.get_node_at_index(-1) == nullptr, "a negative index is rejected");
  check(list.get_node_at_index(3) == nullptr, "index == size is rejected");
  check(list.get_node_at_index(100) == nullptr, "a far too large index is rejected");

  list.set_index(-1, 50);
  list.set_index(3, 50);
  check(list.get_node_at_index(0)->item == 1 && list.get_node_at_index(2)->item == 3,
        "rejected set_index calls left every item alone");
  check(list.size == 3, "rejected calls did not change the size");
}

// The first and the last index are where an off-by-one shows up.
void test_boundary_indexes() {
  LinkedList<int> list;
  for (int i = 0; i < 5; i++) {
    list.append(i * 10);
  }

  check(list.get_node_at_index(0)->item == 0, "the first item can be read");
  check(list.get_node_at_index(4)->item == 40, "the last item can be read");

  list.set_index(0, -1);
  list.set_index(4, -5);
  list.set_index(2, -3);

  cout << "  after setting the first, last and middle items: ";
  list.display();

  check(list.get_node_at_index(0)->item == -1, "the first item can be changed");
  check(list.get_node_at_index(4)->item == -5, "the last item can be changed");
  check(list.get_node_at_index(2)->item == -3, "a middle item can be changed");
  check(list.get_node_at_index(1)->item == 10 && list.get_node_at_index(3)->item == 30,
        "the items in between were left alone");

  // Changing the last item must not break the chain, so appending still has to
  // put the new item after it.
  list.append(60);
  check(list.size == 6 && list.get_node_at_index(5)->item == 60, "append still works afterwards");
}

// Changing an item through the returned node has to change what is in the list,
// because the node is the list's own node and not a copy of it.
void test_node_pointer_is_the_list_node() {
  LinkedList<int> list;
  list.append(4);
  list.append(8);

  Node<int> *second = list.get_node_at_index(1);
  second->item = 88;

  check(list.get_node_at_index(1)->item == 88,
        "writing through the returned node changes the list");
  check(second->next == nullptr, "the last node points nowhere");
  check(list.get_node_at_index(0)->next == second, "the first node points at the second");
}

void test_many_items() {
  LinkedList<int> list;
  for (int i = 0; i < 1000; i++) {
    list.append(i);
  }

  check(list.size == 1000, "1000 items were appended");
  check(list.get_node_at_index(0)->item == 0, "the first of the 1000 items is right");
  check(list.get_node_at_index(999)->item == 999, "the last of the 1000 items is right");
  check(list.get_node_at_index(500)->item == 500, "a middle item of the 1000 is right");

  bool all_right = true;
  for (int i = 0; i < 1000; i++) {
    if (list.get_node_at_index(i)->item != i) {
      all_right = false;
    }
  }
  check(all_right, "every one of the 1000 items is at the index it was appended to");
}

// The same struct, storing something else entirely.
void test_other_types() {
  LinkedList<string> words;
  words.append("hello");
  words.append("linked");
  words.append("list");
  cout << "  strings:     ";
  words.display();
  words.set_index(1, "generic");
  cout << "  after set:   ";
  words.display();
  check(words.get_node_at_index(1)->item == "generic", "a list of strings works");
  check(words.size == 3, "the string list has 3 items");

  LinkedList<double> reals;
  reals.append(1.5);
  reals.append(-2.25);
  cout << "  doubles:     ";
  reals.display();
  check(reals.get_node_at_index(1)->item == -2.25, "a list of doubles works");

  LinkedList<char> letters;
  letters.append('a');
  letters.append('b');
  cout << "  chars:       ";
  letters.display();
  check(letters.get_node_at_index(0)->item == 'a', "a list of chars works");

  // Point has no operators at all. display() is not called on this list,
  // because '<<' does not know how to print a Point.
  LinkedList<Point> points;
  Point origin;
  origin.x = 0;
  origin.y = 0;
  Point corner;
  corner.x = 3;
  corner.y = 4;
  points.append(origin);
  points.append(corner);

  Point moved;
  moved.x = 9;
  moved.y = 9;
  points.set_index(0, moved);

  check(points.size == 2, "a list of a custom struct works");
  check(points.get_node_at_index(0)->item.x == 9 && points.get_node_at_index(0)->item.y == 9,
        "the custom struct item was replaced");
  check(points.get_node_at_index(1)->item.x == 3, "the other custom struct item was left alone");

  // A list of lists is just another type as far as the template is concerned.
  LinkedList<LinkedList<int> *> lists;
  LinkedList<int> inner;
  inner.append(42);
  lists.append(&inner);
  check(lists.get_node_at_index(0)->item->get_node_at_index(0)->item == 42,
        "a list can even hold pointers to other lists");
}

int main() {
  cout << "The scaffold test" << endl;
  test_scaffold();

  cout << endl << "An empty list" << endl;
  test_empty_list();

  cout << endl << "Indexes that do not exist" << endl;
  test_out_of_range_indexes();

  cout << endl << "The first, last and middle indexes" << endl;
  test_boundary_indexes();

  cout << endl << "The returned node belongs to the list" << endl;
  test_node_pointer_is_the_list_node();

  cout << endl << "A list of 1000 items" << endl;
  test_many_items();

  cout << endl << "Lists of other types" << endl;
  test_other_types();

  cout << endl << checks_run << " checks run, " << checks_failed << " failed" << endl;

  if (checks_failed > 0) {
    return 1;
  }

  cout << "Everything seems fine : )" << endl;
  return 0;
}
