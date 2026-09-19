// File: min-of-three.cpp

#include <format>
#include <iostream>

int main() {
  int a{};
  int b{};
  int c{};

  std::cin >> a >> b >> c;

  int min{};
  if (a > b) {
    if (b > c) {
      min = c;
    } else {  // b <= c and b < a
      min = b;
    }
  } else {  // a <= b
    if (a < c) {
      min = a;
    } else {  // c <= a <= b
      min = c;
    }
  }

  std::cout << std::format("min({}, {}, {}) = {}\n", a, b, c, min);

  return 0;
}
