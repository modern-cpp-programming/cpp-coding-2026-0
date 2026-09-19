// File: min-of-two.cpp

#include <format>
#include <iostream>

int main() {
  int a{};
  int b{};

  std::cin >> a >> b;

  int min{};
  if (a >= b) {
    min = b;
  } else {
    min = a;
  }

  std::cout << std::format("min({}, {}) = {}\n", a, b, min);

  return 0;
}
