// File: swap-values-wrong.cpp
// WRONG: swapping by value does not modify the caller's variables

#include <format>
#include <iostream>

void swap_values(int a, int b) {
  int temp{a};
  a = b;
  b = temp;
}

int main() {
  int x{5};
  int y{10};

  swap_values(x, y);

  std::cout << std::format("x = {}, y = {}\n", x, y);
  return 0;
}
