// File: binary-search-vector-function.cpp

#include <format>
#include <iostream>
#include <vector>

int binary_search(const std::vector<int>& values, int target) {
  int low{0};
  int high{static_cast<int>(values.size()) - 1};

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
  return -1;
}

int main() {
  std::vector<int> values{12, 23, 34, 45, 56, 67, 78, 89, 90};

  int index{binary_search(values, 34)};
  std::cout << std::format("The index of 34 is {}\n", index);

  return 0;
}
