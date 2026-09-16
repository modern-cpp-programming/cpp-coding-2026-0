// File: circle.cpp

#include <iomanip>
#include <iostream>

int main() {
  int radius{10};

  double circumference{2 * 3.14159 * radius};
  double area{3.14159 * radius * radius};

  std::cout << "radius = " << radius << '\n';

  std::cout << std::fixed << std::setprecision(2);
  std::cout << "circumference = " << circumference << '\n';
  std::cout << "area = " << area;

  return 0;
}
