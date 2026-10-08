// File: merge.cpp
#include <iostream>
#include <vector>

int main() {
  // The two sorted arrays to be merged.
  std::vector<int> left{1, 3, 5, 7, 9};
  std::vector<int> right{0, 2, 4, 6, 8, 10};

  int len_l{static_cast<int>(left.size())};
  int len_r{static_cast<int>(right.size())};

  // Merge until one of the two arrays is exhausted.
  int l{0};
  int r{0};
  while (l < len_l && r < len_r) {
    if (left[l] <= right[r]) {
      std::cout << left[l] << ' ';
      ++l;
    } else {
      std::cout << right[r] << ' ';
      ++r;
    }
  }

  // Append the remaining elements of the other array.
  while (l < len_l) {
    std::cout << left[l] << ' ';
    ++l;
  }

  while (r < len_r) {
    std::cout << right[r] << ' ';
    ++r;
  }
  std::cout << '\n';
}
