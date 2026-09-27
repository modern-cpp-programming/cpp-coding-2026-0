// File: min-array-input-known-size.cpp

#include <iostream>

int main() {
  constexpr int NUM{5};
  int numbers[NUM]{};

  for (int i{0}; i < NUM; i++) {
    std::cin >> numbers[i];
  }

  int min{numbers[0]};
  for (int i{1}; i < NUM; i++) {
    if (numbers[i] < min) {
      min = numbers[i];
    }
  }

  std::cout << "min = " << min << '\n';

  return 0;
}
