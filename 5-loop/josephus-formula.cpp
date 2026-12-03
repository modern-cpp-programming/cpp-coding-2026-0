// File: josephus-formula.cpp
#include <bit>
#include <iostream>

int main() {
  unsigned n{};
  std::cin >> n;

  unsigned highest_power{std::bit_floor(n)};
  unsigned survivor{2 * (n - highest_power) + 1};

  std::cout << "Survivor: " << survivor << '\n';
}
