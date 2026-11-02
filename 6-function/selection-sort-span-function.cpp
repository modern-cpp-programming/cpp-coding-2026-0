// File: selection-sort-span-function.cpp

#include <array>
#include <iostream>
#include <span>
#include <utility>

void selection_sort(std::span<int> numbers) {
  for (int start{0}; start < static_cast<int>(numbers.size()) - 1; ++start) {
    int min_index{start};
    for (int i{start + 1}; i < static_cast<int>(numbers.size()); ++i) {
      if (numbers[i] < numbers[min_index]) {
        min_index = i;
      }
    }
    if (min_index != start) {
      std::swap(numbers[start], numbers[min_index]);
    }
  }
}

int main() {
  std::array<int, 9> numbers{36, 72, 98, 13, 29, 52, 87, 66, 51};

  selection_sort(numbers);

  for (int value : numbers) {
    std::cout << value << ' ';
  }
  std::cout << '\n';

  return 0;
}
