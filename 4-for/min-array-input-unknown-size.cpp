// File: min-array-input-unknown-size.cpp

#include <iostream>

int main() {
  constexpr int MAX_SIZE{10000};
  int numbers[MAX_SIZE]{};

  int size{};
  std::cin >> size;

  for (int i{0}; i < size; i++) {
    std::cin >> numbers[i];
  }

  int min{numbers[0]};
  for (int i{1}; i < size; i++) {
    if (numbers[i] < min) {
      min = numbers[i];
    }
  }

  std::cout << "min = " << min << '\n';

  return 0;
}
