#include <cstdlib>
#include <ctime>
#include <iostream>
#include <string>

using namespace std;

// SUBTASK 1
// Rectangles are ordered by their area, so the two comparison operators both
// work out the areas first and then compare those.
struct Rectangle {
  int width;
  int height;

  int area() const {
    return width * height;
  }

  // Called whenever two Rectangles are compared with '<'. The left side of the
  // operator is the object the method is called on, the right side is the
  // parameter. The parameter is a const reference so the Rectangle is not
  // copied and cannot be modified by the comparison.
  bool operator<(const Rectangle &right) const {
    return area() < right.area();
  }

  // Merge Sort needs to know whether the left item may be taken when the two
  // items are equal, which is what '<=' answers.
  bool operator<=(const Rectangle &right) const {
    return area() <= right.area();
  }
};

// SUBTASK 2
// The same Insertion Sort as Week 1, except the item type is now the template
// parameter T instead of int. The compiler writes one version of this function
// per type it is called with, so the only thing T has to provide is '<'.
template <typename T> void insertion_sort(T items[], int n) {
  for (int i = 1; i < n; i++) {
    // items[0]..items[i-1] are already sorted, so the item at i is lifted out
    // and every sorted item larger than it slides one place to the right.
    T key = items[i];
    int j = i - 1;

    while (j >= 0 && key < items[j]) {
      items[j + 1] = items[j];
      j = j - 1;
    }

    items[j + 1] = key;
  }
}

// SUBTASK 3
// Merges the two sorted halves items[left..middle] and items[middle+1..right]
// back into items[left..right].
template <typename T> void merge(T items[], int left, int middle, int right) {
  int left_size = middle - left + 1;
  int right_size = right - middle;

  // The merge writes over items[left..right] while it still has to read both
  // halves, so each half is copied out of the way first.
  T *left_half = new T[left_size];
  T *right_half = new T[right_size];

  for (int i = 0; i < left_size; i++) {
    left_half[i] = items[left + i];
  }
  for (int j = 0; j < right_size; j++) {
    right_half[j] = items[middle + 1 + j];
  }

  int i = 0;
  int j = 0;
  int k = left;

  // Keep taking the smaller of the two front items. Taking the left one when
  // they are equal keeps equal items in their original order, which is why
  // this needs '<=' rather than '<'.
  while (i < left_size && j < right_size) {
    if (left_half[i] <= right_half[j]) {
      items[k] = left_half[i];
      i = i + 1;
    } else {
      items[k] = right_half[j];
      j = j + 1;
    }
    k = k + 1;
  }

  // One half runs out first; whatever is left in the other half is already in
  // order and just follows on.
  while (i < left_size) {
    items[k] = left_half[i];
    i = i + 1;
    k = k + 1;
  }
  while (j < right_size) {
    items[k] = right_half[j];
    j = j + 1;
    k = k + 1;
  }

  delete[] left_half;
  delete[] right_half;
}

// Sorts items[left..right] in place. Both ends are inclusive.
template <typename T> void merge_sort_range(T items[], int left, int right) {
  // 0 or 1 items are already sorted. This also catches an empty array, where
  // right is -1.
  if (left >= right) {
    return;
  }

  // Written this way rather than (left + right) / 2 so that the addition cannot
  // overflow on a large array.
  int middle = left + (right - left) / 2;

  merge_sort_range(items, left, middle);
  merge_sort_range(items, middle + 1, right);
  merge(items, left, middle, right);
}

// The version the tests call: sorts the whole array of n items.
template <typename T> void merge_sort(T items[], int n) {
  merge_sort_range(items, 0, n - 1);
}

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

// True when items[0]..items[n-1] are in non-decreasing order. Only '<' is used,
// so this works for every type the sorts work for.
template <typename T> bool is_sorted_ascending(T items[], int n) {
  for (int i = 1; i < n; i++) {
    if (items[i] < items[i - 1]) {
      return false;
    }
  }
  return true;
}

template <typename T> void copy_array(T source[], T destination[], int n) {
  for (int i = 0; i < n; i++) {
    destination[i] = source[i];
  }
}

bool same_rectangles(Rectangle a[], Rectangle b[], int n) {
  for (int i = 0; i < n; i++) {
    if (a[i].width != b[i].width || a[i].height != b[i].height) {
      return false;
    }
  }
  return true;
}

// Checks that the sorted array still holds exactly the areas the original had,
// duplicates included, by matching each area off against an unused partner.
// A sort that loses or duplicates an item would still look sorted without this.
bool same_areas(Rectangle sorted[], Rectangle original[], int n) {
  bool *used = new bool[n];
  for (int i = 0; i < n; i++) {
    used[i] = false;
  }

  bool result = true;
  for (int i = 0; i < n; i++) {
    bool found = false;
    for (int j = 0; j < n; j++) {
      if (!found && !used[j] && original[j].area() == sorted[i].area()) {
        used[j] = true;
        found = true;
      }
    }
    if (!found) {
      result = false;
    }
  }

  delete[] used;
  return result;
}

void print_rectangles(Rectangle rects[], int n) {
  cout << "[";
  for (int i = 0; i < n; i++) {
    if (i > 0) {
      cout << ", ";
    }
    // Wrap after every fifth rectangle, otherwise a long array runs off the
    // side of the terminal.
    if (i > 0 && i % 5 == 0) {
      cout << endl << "                 ";
    }
    cout << rects[i].width << "x" << rects[i].height << " (" << rects[i].area() << ")";
  }
  cout << "]" << endl;
}

Rectangle make_rectangle(int width, int height) {
  Rectangle rect;
  rect.width = width;
  rect.height = height;
  return rect;
}

// ---------------------------------------------------------------------------
// Tests
// ---------------------------------------------------------------------------

// The example from the Subtask 1 brief: a 10x3 rectangle (area 30) is smaller
// than a 9x4 one (area 36).
void test_rectangle_operators() {
  Rectangle a = make_rectangle(10, 3);
  Rectangle b = make_rectangle(9, 4);

  if (a < b) {
    cout << "  YES" << endl;
  } else {
    cout << "  NO" << endl;
  }

  check(a < b, "10x3 is smaller than 9x4 (30 < 36)");
  check(!(b < a), "9x4 is not smaller than 10x3");
  check(a <= b, "10x3 <= 9x4");

  // Different shapes with the same area must compare as equal, which means
  // neither is smaller than the other but each is <= the other.
  Rectangle tall = make_rectangle(2, 18);
  Rectangle wide = make_rectangle(6, 6);
  check(!(tall < wide) && !(wide < tall), "2x18 and 6x6 have equal area, neither is smaller");
  check(tall <= wide && wide <= tall, "2x18 <= 6x6 and 6x6 <= 2x18");

  // A rectangle with a zero side has area 0 and must be the smallest.
  Rectangle flat = make_rectangle(0, 7);
  check(flat < a, "0x7 (area 0) is smaller than 10x3");
}

// The test from the scaffold: sort the same random rectangles with both sorts
// and check the two results agree.
void test_scaffold() {
  Rectangle rects_1[10], rects_2[10];

  for (int i = 0; i < 10; i++) {
    rects_1[i].width = rand() % 20;
    rects_1[i].height = rand() % 20;
    rects_2[i].width = rects_1[i].width;
    rects_2[i].height = rects_1[i].height;
  }

  cout << "  before        ";
  print_rectangles(rects_1, 10);

  insertion_sort(rects_1, 10);
  merge_sort(rects_2, 10);

  cout << "  insertion     ";
  print_rectangles(rects_1, 10);
  cout << "  merge         ";
  print_rectangles(rects_2, 10);

  int last_area = -1;
  bool ascending = true;
  for (int i = 0; i < 10; i++) {
    int cur_area = rects_1[i].width * rects_1[i].height;
    if (cur_area < last_area) {
      ascending = false;
    }
    last_area = cur_area;
  }

  check(ascending, "insertion_sort put the 10 rectangles in ascending order of area");
  check(same_rectangles(rects_1, rects_2, 10), "both sorts produced the same array");
}

// Arrays that are easy to get wrong: nothing to sort, one item, two items in
// both orders, an array that is already sorted, and one in reverse order.
void test_rectangle_edge_cases() {
  // An empty array. Passing n = 0 must simply do nothing; merge_sort in
  // particular is called with right = -1 here.
  Rectangle empty[1];
  empty[0] = make_rectangle(3, 3);
  insertion_sort(empty, 0);
  merge_sort(empty, 0);
  check(empty[0].width == 3 && empty[0].height == 3, "sorting 0 items leaves the array alone");

  Rectangle single[1];
  single[0] = make_rectangle(4, 5);
  insertion_sort(single, 1);
  merge_sort(single, 1);
  check(single[0].area() == 20, "sorting 1 item leaves the array alone");

  Rectangle pair_wrong[2];
  pair_wrong[0] = make_rectangle(10, 10);
  pair_wrong[1] = make_rectangle(1, 1);
  Rectangle pair_copy[2];
  copy_array(pair_wrong, pair_copy, 2);
  insertion_sort(pair_wrong, 2);
  merge_sort(pair_copy, 2);
  check(pair_wrong[0].area() == 1 && pair_wrong[1].area() == 100, "insertion_sort swaps 2 items");
  check(pair_copy[0].area() == 1 && pair_copy[1].area() == 100, "merge_sort swaps 2 items");

  Rectangle sorted[5];
  for (int i = 0; i < 5; i++) {
    sorted[i] = make_rectangle(1, i + 1);
  }
  Rectangle sorted_copy[5];
  copy_array(sorted, sorted_copy, 5);
  insertion_sort(sorted, 5);
  merge_sort(sorted_copy, 5);
  check(is_sorted_ascending(sorted, 5), "an already sorted array stays sorted (insertion)");
  check(is_sorted_ascending(sorted_copy, 5), "an already sorted array stays sorted (merge)");

  Rectangle reversed[5];
  for (int i = 0; i < 5; i++) {
    reversed[i] = make_rectangle(1, 5 - i);
  }
  Rectangle reversed_copy[5];
  copy_array(reversed, reversed_copy, 5);
  insertion_sort(reversed, 5);
  merge_sort(reversed_copy, 5);
  check(is_sorted_ascending(reversed, 5), "a reversed array gets sorted (insertion)");
  check(is_sorted_ascending(reversed_copy, 5), "a reversed array gets sorted (merge)");
  check(same_rectangles(reversed, reversed_copy, 5), "both sorts agree on the reversed array");
}

// Rectangles with equal areas but different shapes. Both sorts are stable, so
// equal items must come out in the order they went in, which is also why the
// two sorts can be expected to produce identical arrays.
void test_equal_areas_keep_their_order() {
  Rectangle rects[6];
  rects[0] = make_rectangle(1, 12); // area 12
  rects[1] = make_rectangle(2, 6);  // area 12
  rects[2] = make_rectangle(3, 4);  // area 12
  rects[3] = make_rectangle(1, 2);  // area 2
  rects[4] = make_rectangle(12, 1); // area 12
  rects[5] = make_rectangle(2, 1);  // area 2

  Rectangle copy[6];
  copy_array(rects, copy, 6);

  insertion_sort(rects, 6);
  merge_sort(copy, 6);

  cout << "  insertion     ";
  print_rectangles(rects, 6);
  cout << "  merge         ";
  print_rectangles(copy, 6);

  check(is_sorted_ascending(rects, 6), "equal areas: insertion_sort output is ordered");
  check(is_sorted_ascending(copy, 6), "equal areas: merge_sort output is ordered");
  check(same_rectangles(rects, copy, 6), "equal areas: both sorts produced the same array");
  check(rects[0].width == 1 && rects[1].width == 2, "the two area-2 rectangles kept their order");
  check(rects[2].width == 1 && rects[3].width == 2 && rects[4].width == 3 && rects[5].width == 12,
        "the four area-12 rectangles kept their order");
}

// A larger random array, checked three ways: the result is ordered, it still
// holds the same areas as the input, and the two sorts agree.
void test_large_random_array() {
  const int n = 200;
  Rectangle *original = new Rectangle[n];
  Rectangle *by_insertion = new Rectangle[n];
  Rectangle *by_merge = new Rectangle[n];

  for (int i = 0; i < n; i++) {
    // A small range of sides on purpose, so plenty of areas repeat.
    original[i] = make_rectangle(rand() % 12, rand() % 12);
  }
  copy_array(original, by_insertion, n);
  copy_array(original, by_merge, n);

  insertion_sort(by_insertion, n);
  merge_sort(by_merge, n);

  check(is_sorted_ascending(by_insertion, n),
        "200 random rectangles: insertion_sort output ordered");
  check(is_sorted_ascending(by_merge, n), "200 random rectangles: merge_sort output ordered");
  check(same_areas(by_insertion, original, n),
        "insertion_sort kept every area, none added or lost");
  check(same_areas(by_merge, original, n), "merge_sort kept every area, none added or lost");
  check(same_rectangles(by_insertion, by_merge, n), "200 random rectangles: both sorts agree");

  delete[] original;
  delete[] by_insertion;
  delete[] by_merge;
}

// The point of the templates: the very same two functions sort the built-in
// types as well, without a single line being written again.
void test_other_types() {
  int numbers[8] = {5, -3, 42, 0, 5, -100, 17, 8};
  int numbers_copy[8];
  copy_array(numbers, numbers_copy, 8);
  insertion_sort(numbers, 8);
  merge_sort(numbers_copy, 8);
  cout << "  ints          [";
  for (int i = 0; i < 8; i++) {
    if (i > 0) {
      cout << ", ";
    }
    cout << numbers[i];
  }
  cout << "]" << endl;
  check(is_sorted_ascending(numbers, 8), "int array sorted by insertion_sort");
  check(is_sorted_ascending(numbers_copy, 8), "int array sorted by merge_sort");
  check(numbers[0] == -100 && numbers[7] == 42, "int array has the right smallest and largest");

  double reals[5] = {2.5, -1.25, 2.5, 0.0, 100.75};
  double reals_copy[5];
  copy_array(reals, reals_copy, 5);
  insertion_sort(reals, 5);
  merge_sort(reals_copy, 5);
  check(is_sorted_ascending(reals, 5), "double array sorted by insertion_sort");
  check(is_sorted_ascending(reals_copy, 5), "double array sorted by merge_sort");

  char letters[6] = {'d', 'a', 'z', 'a', 'm', 'b'};
  insertion_sort(letters, 6);
  check(is_sorted_ascending(letters, 6), "char array sorted by insertion_sort");

  // string already provides '<' and '<=', so it works with no extra code.
  string words[5] = {"pear", "apple", "fig", "apple", "banana"};
  string words_copy[5];
  copy_array(words, words_copy, 5);
  insertion_sort(words, 5);
  merge_sort(words_copy, 5);
  cout << "  strings       [";
  for (int i = 0; i < 5; i++) {
    if (i > 0) {
      cout << ", ";
    }
    cout << words[i];
  }
  cout << "]" << endl;
  check(is_sorted_ascending(words, 5), "string array sorted by insertion_sort");
  check(is_sorted_ascending(words_copy, 5), "string array sorted by merge_sort");
  check(words[0] == "apple" && words[4] == "pear", "string array has the right first and last");
}

int main() {
  srand(time(nullptr));

  cout << "Subtask 1 - comparing rectangles by area" << endl;
  test_rectangle_operators();

  cout << endl << "Subtasks 2 and 3 - the scaffold test" << endl;
  test_scaffold();

  cout << endl << "Edge cases - empty, single, pair, sorted and reversed arrays" << endl;
  test_rectangle_edge_cases();

  cout << endl << "Rectangles with equal areas" << endl;
  test_equal_areas_keep_their_order();

  cout << endl << "200 random rectangles" << endl;
  test_large_random_array();

  cout << endl << "The same two sorts on other types" << endl;
  test_other_types();

  cout << endl << checks_run << " checks run, " << checks_failed << " failed" << endl;

  if (checks_failed > 0) {
    cout << "The sorted arrays don't match!" << endl;
    return 1;
  }

  cout << "Everything seems fine : )" << endl;
  return 0;
}
