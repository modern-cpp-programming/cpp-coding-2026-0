// File: bubble-sort-optimized.cpp
// Optimized version: stop early when no swap happens in a pass.
#include <iostream>
#include <vector>

int main() {
  int value{};
  std::vector<int> numbers;
  while (std::cin >> value) {
    numbers.push_back(value);
  }

  int len{static_cast<int>(numbers.size())};

  for (int i{0}; i < len - 1; ++i) {
    // Track whether any swap happens in this pass.
    bool has_swap{false};

    for (int j{0}; j < len - i - 1; ++j) {
      if (numbers[j] > numbers[j + 1]) {
        int temp{numbers[j]};
        numbers[j] = numbers[j + 1];
        numbers[j + 1] = temp;
        has_swap = true;
      }
    }

    // If no swap happens, the array is already sorted.
    if (!has_swap) {
      break;
    }
  }

  for (int x : numbers) {
    std::cout << x << ' ';
  }
  std::cout << '\n';
}
