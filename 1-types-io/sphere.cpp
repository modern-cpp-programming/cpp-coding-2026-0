// File: sphere.cpp

#include <cmath>
#include <iomanip>
#include <iostream>

int main() {
  const double PI{3.14159};

  int radius{100};

  double surface_area{4 * PI * std::pow(radius, 2)};
  double volume{4.0 / 3 * PI * std::pow(radius, 3)};

  std::cout << std::left << std::fixed << std::setprecision(4);
  std::cout << std::setw(15) << surface_area << " : surface_area\n";
  std::cout << std::setw(15) << volume << " : volume";

  return 0;
}
