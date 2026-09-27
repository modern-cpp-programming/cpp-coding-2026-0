// File: min-array-while.cpp

#include <iostream>

int main() {
  constexpr int NUM{5};
  int numbers[NUM]{23, 56, 19, 11, 78};

  int min{numbers[0]};
  int i{1};
  while (i < NUM) {
    if (numbers[i] < min) {
      min = numbers[i];
    }
    i++;
  }

  std::cout << "min = " << min << '\n';

  return 0;
}
