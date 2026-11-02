// File: selection-sort-min-index-function.cpp

#include <array>
#include <iostream>

int index_of_min(std::array<int, 9> numbers, int start) {
  int min_index{start};
  for (int i{start + 1}; i < static_cast<int>(numbers.size()); ++i) {
    if (numbers[i] < numbers[min_index]) {
      min_index = i;
    }
  }
  return min_index;
}

int main() {
  std::array<int, 9> numbers{36, 72, 98, 13, 29, 52, 87, 66, 51};

  for (int start{0}; start < static_cast<int>(numbers.size()) - 1; ++start) {
    int min_index{index_of_min(numbers, start)};
    if (min_index != start) {
      int temp{numbers[start]};
      numbers[start] = numbers[min_index];
      numbers[min_index] = temp;
    }
  }

  for (int value : numbers) {
    std::cout << value << ' ';
  }
  std::cout << '\n';

  return 0;
}
