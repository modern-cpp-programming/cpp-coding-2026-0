// File: binary-search-array-function.cpp

#include <array>
#include <format>
#include <iostream>

int binary_search(const std::array<int, 9>& values, int target) {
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
  std::array<int, 9> values{12, 23, 34, 45, 56, 67, 78, 89, 90};

  int index{binary_search(values, 34)};
  std::cout << std::format("The index of 34 is {}\n", index);

  return 0;
}
