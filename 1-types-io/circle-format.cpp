// File: circle-format.cpp

#include <format>
#include <iostream>

int main() {
  int radius{10};

  double circumference{2 * 3.14159 * radius};
  double area{3.14159 * radius * radius};

  std::cout << std::format("radius = {}\ncircumference = {:.2f}\narea = {:.2f}\n", radius, circumference, area);
  return 0;
}
