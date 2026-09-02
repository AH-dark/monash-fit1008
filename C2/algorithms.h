#pragma once

template <typename T> void merge(T items[], int left, int middle, int right) {
  int left_size = middle - left + 1;
  int right_size = right - middle;

  T *left_half = new T[left_size];
  T *right_half = new T[right_size];

  for (int i = 0; i < left_size; i++) {
    left_half[i] = items[left + i];
  }
  for (int i = 0; i < right_size; i++) {
    right_half[i] = items[middle + 1 + i];
  }

  int left_index = 0;
  int right_index = 0;
  int item_index = left;

  while (left_index < left_size && right_index < right_size) {
    if (left_half[left_index] <= right_half[right_index]) {
      items[item_index] = left_half[left_index];
      left_index = left_index + 1;
    } else {
      items[item_index] = right_half[right_index];
      right_index = right_index + 1;
    }
    item_index = item_index + 1;
  }

  while (left_index < left_size) {
    items[item_index] = left_half[left_index];
    left_index = left_index + 1;
    item_index = item_index + 1;
  }
  while (right_index < right_size) {
    items[item_index] = right_half[right_index];
    right_index = right_index + 1;
    item_index = item_index + 1;
  }

  delete[] left_half;
  delete[] right_half;
}

template <typename T> void merge_sort_range(T items[], int left, int right) {
  if (left >= right) {
    return;
  }

  int middle = left + (right - left) / 2;
  merge_sort_range(items, left, middle);
  merge_sort_range(items, middle + 1, right);
  merge(items, left, middle, right);
}

template <typename T> void merge_sort(T items[], int size) {
  merge_sort_range(items, 0, size - 1);
}
