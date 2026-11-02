// File: binary-search-span-function.cpp

#include <array>
#include <format>
#include <iostream>
#include <span>
#include <vector>

int binary_search(std::span<const int> values, int target) {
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
  int c_array[]{12, 23, 34, 45, 56, 67, 78, 89, 90};
  std::array<int, 9> std_array{12, 23, 34, 45, 56, 67, 78, 89, 90};
  std::vector<int> std_vector{12, 23, 34, 45, 56, 67, 78, 89, 90};

  std::cout << std::format("c_array: {}\n", binary_search(c_array, 34));
  std::cout << std::format("std_array: {}\n", binary_search(std_array, 34));
  std::cout << std::format("std_vector: {}\n", binary_search(std_vector, 34));

  return 0;
}
