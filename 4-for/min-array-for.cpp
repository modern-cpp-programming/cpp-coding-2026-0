// File: min-array-for.cpp

#include <iostream>

int main() {
  constexpr int NUM{5};
  int numbers[NUM]{23, 56, 19, 11, 78};

  int min{numbers[0]};
  for (int i{1}; i < NUM; i++) {
    if (numbers[i] < min) {
      min = numbers[i];
    }
  }

  std::cout << "min = " << min << '\n';

  return 0;
}
