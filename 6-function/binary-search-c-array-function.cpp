// File: binary-search-c-array-function.cpp

#include <format>
#include <iostream>

int binary_search(const int values[], int size, int target) {
  int low{0};
  int high{size - 1};

  while (low <= high) {
    int mid{low + (high - low) / 2};
    if (values[mid] == target) {
      return mid;
    }
    if (values[mid] < target) {
      low = mid + 1;
    } else {
      high = mid - 1;
    }
  }
  return -1;  // not found
}

int main() {
  int values[]{12, 23, 34, 45, 56, 67, 78, 89, 90};
  int size{static_cast<int>(sizeof(values) / sizeof(values[0]))};

  int index{binary_search(values, size, 34)};
  std::cout << std::format("The index of 34 is {}\n", index);

  index = binary_search(values, size, 0);
  std::cout << std::format("The index of 0 is {}\n", index);

  return 0;
}
