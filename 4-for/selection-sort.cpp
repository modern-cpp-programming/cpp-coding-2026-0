// File: selection-sort.cpp
#include <iostream>

int main() {
  constexpr int LEN{20};
  int numbers[LEN]{};

  int len{0};
  while (len < LEN && std::cin >> numbers[len]) {
    ++len;
  }

  for (int i{0}; i < len; i++) {
    std::cout << numbers[i] << ' ';
  }
  std::cout << '\n';

  // Selection sort.
  for (int i{0}; i < len; i++) {
    // numbers[0 .. i-1] contains the correct elements.
    // Find the minimum of numbers[i .. len-1].
    int min{numbers[i]};
    int min_index{i};

    for (int j{i + 1}; j < len; j++) {
      if (numbers[j] < min) {
        min = numbers[j];
        min_index = j;
      }
    }

    // Swap numbers[i] and numbers[min_index].
    int temp{numbers[i]};
    numbers[i] = numbers[min_index];
    numbers[min_index] = temp;

    // Now numbers[0 .. i] contains the correct elements.
  }
  // Now numbers[0 .. len-1] is sorted.

  for (int i{0}; i < len; i++) {
    std::cout << numbers[i] << ' ';
  }
  std::cout << '\n';

  return 0;
}
