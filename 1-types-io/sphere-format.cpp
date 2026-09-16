// File: sphere-format.cpp

#include <cmath>
#include <format>
#include <iostream>

int main() {
  constexpr double PI{3.14159};

  int radius{100};

  double surface_area{4 * PI * std::pow(radius, 2)};
  double volume{4.0 / 3 * PI * std::pow(radius, 3)};

  std::cout << std::format("{:<15.4f} : surface_area\n{:<15.4f} : volume", surface_area, volume);

  return 0;
}
