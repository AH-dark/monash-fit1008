#include <cstdlib>
#include <ctime>
#include <iostream>

using namespace std;

/// This function simulates giving us the number of available servers.
/// Ignore its implementation, all you need to know is that when you call
/// this function it returns an integer greater than 1. And you may assume it
/// does so in O(1) time.
/// No other assumptions can be made about this function.
int available_servers() {
  return 2 + rand() % 100;
}

/// `sublists` is the arrays that need to be merged
/// `sublist_sizes` is the size of each of those arrays (i.e. sublists[i] will have sublist_sizes[i]
/// items)
/// `number_of_sublists` is the number of sublists passed to the function in the previous 2
/// parameters
///
/// The lists are merged two at a time, in rounds. Every round pairs up the lists that are still
/// left and merges each pair, so the number of lists halves each time and about log2(k) rounds are
/// needed. One round copies every item at most once, which makes the whole call cost about
/// (total items) * log2(k) instead of the (total items) * k a repeated "smallest of all k fronts"
/// scan would cost.
///
/// The array that comes back is always a new array on the heap; the arrays that were passed in are
/// left alone and still belong to the caller.
int *merge_sorted_lists(int **sublists, int *sublist_sizes, int number_of_sublists) {
  // Defensive: nothing to merge means an empty result. merge_sort never asks for this, but the
  // loops below would read past the ends of the arrays if it did.
  if (number_of_sublists <= 0) {
    return new int[0];
  }

  // Working copies of the pointers and sizes, because each round overwrites the front of these
  // arrays with the lists it produced.
  int **lists = new int *[number_of_sublists];
  int *sizes = new int[number_of_sublists];

  // A list is temporary if this function created it. Only those may be deleted here; the lists the
  // caller handed over are the caller's to delete.
  bool *temporary = new bool[number_of_sublists];

  int count = number_of_sublists;
  for (int i = 0; i < count; i++) {
    lists[i] = sublists[i];
    sizes[i] = sublist_sizes[i];
    temporary[i] = false;
  }

  while (count > 1) {
    int next_count = 0;

    for (int pair = 0; pair + 1 < count; pair = pair + 2) {
      int *left = lists[pair];
      int *right = lists[pair + 1];
      int left_size = sizes[pair];
      int right_size = sizes[pair + 1];

      int merged_size = left_size + right_size;
      int *merged = new int[merged_size];

      // Ordinary two way merge: keep taking the smaller of the two fronts. Taking the left one when
      // they are equal keeps equal values in their original order.
      int i = 0;
      int j = 0;
      int m = 0;
      while (i < left_size && j < right_size) {
        if (left[i] <= right[j]) {
          merged[m] = left[i];
          i = i + 1;
        } else {
          merged[m] = right[j];
          j = j + 1;
        }
        m = m + 1;
      }
      while (i < left_size) {
        merged[m] = left[i];
        i = i + 1;
        m = m + 1;
      }
      while (j < right_size) {
        merged[m] = right[j];
        j = j + 1;
        m = m + 1;
      }

      if (temporary[pair]) {
        delete[] left;
      }
      if (temporary[pair + 1]) {
        delete[] right;
      }

      // next_count is always pair / 2, so this never overwrites a list this round still has to
      // read.
      lists[next_count] = merged;
      sizes[next_count] = merged_size;
      temporary[next_count] = true;
      next_count = next_count + 1;
    }

    // An odd number of lists leaves the last one without a partner, so it just moves on to the next
    // round as it is.
    if (count % 2 == 1) {
      lists[next_count] = lists[count - 1];
      sizes[next_count] = sizes[count - 1];
      temporary[next_count] = temporary[count - 1];
      next_count = next_count + 1;
    }

    count = next_count;
  }

  int *result;
  if (temporary[0]) {
    result = lists[0];
  } else {
    // Only one list was passed in, so no merge happened. It cannot be handed back directly, because
    // the caller owns it and also expects to own the returned array.
    result = new int[sizes[0]];
    for (int i = 0; i < sizes[0]; i++) {
      result[i] = lists[0][i];
    }
  }

  delete[] lists;
  delete[] sizes;
  delete[] temporary;

  return result;
}

int *merge_sort(int *items, int n) {
  // Ask for the next k (the number of servers currently available)
  int k = available_servers();
  if (k > n)
    k = n;

  // Base case: 0 or 1 items are already sorted. The copy is still made on the heap so that every
  // call returns an array the caller can delete.
  if (n <= 1) {
    int *sorted = new int[n];
    for (int i = 0; i < n; i++) {
      sorted[i] = items[i];
    }
    return sorted;
  }

  // n is at least 2 here and k was capped at n, so k is between 2 and n and every part gets at
  // least one item. That guarantees each part is strictly smaller than n and the recursion ends.
  int **sublists = new int *[k];
  int *sublist_sizes = new int[k];

  // Split into k parts. Each part gets n / k items and the first n % k parts get one extra, so no
  // two parts differ by more than one item.
  int base_size = n / k;
  int remainder = n % k;
  int next = 0;
  for (int part = 0; part < k; part++) {
    int size = base_size;
    if (part < remainder) {
      size = size + 1;
    }
    sublist_sizes[part] = size;

    sublists[part] = new int[size];
    for (int i = 0; i < size; i++) {
      sublists[part][i] = items[next];
      next = next + 1;
    }
  }

  // Sort every part with the same function, replacing each part with its sorted version.
  for (int part = 0; part < k; part++) {
    int *unsorted = sublists[part];
    sublists[part] = merge_sort(unsorted, sublist_sizes[part]);
    delete[] unsorted;
  }

  // Put the k sorted parts back together into one array.
  int *sorted = merge_sorted_lists(sublists, sublist_sizes, k);

  for (int part = 0; part < k; part++) {
    delete[] sublists[part];
  }
  delete[] sublists;
  delete[] sublist_sizes;

  return sorted;
}

int main(int argc, char **argv) {

  // Only the number of arguments matters here, not the arguments themselves. Naming argv is part
  // of main's signature, so it is discarded explicitly to keep the build free of warnings.
  (void)argv;

  bool data_from_console = argc == 1; // run './a.out' and './a.out bottom text' to see the
                                      // difference

  int *sorted;
  int n;

  if (data_from_console) {

    srand(10001);

    cout << "Enter number of data values:" << endl;
    cin >> n;
    int *data = new int[n];
    cout << "Enter data values:" << endl;
    for (int i = 0; i < n; i++) {
      cin >> data[i];
    }
    sorted = merge_sort(data, n);
    delete[] data;
  } else {
    srand(time(nullptr));
    n = 10;
    int data[] = {9, 4, 7, 2, 1, 6, 8, 3, 5, 0};

    sorted = merge_sort(data, n);
  }

  cout << "Sorted values:" << endl;
  for (int i = 0; i < n; i++) {
    cout << sorted[i] << " ";
    if ((i & 31) == 31)
      cout << '\n'; // Break up lines so that line by line diff is useful
  }
  cout << endl;

  delete[] sorted;

  return 0;
}
