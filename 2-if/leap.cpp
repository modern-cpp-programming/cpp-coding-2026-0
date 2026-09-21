// File: leap.cpp

#include <format>
#include <iostream>

int main() {
  int year{};
  std::cin >> year;

  bool leap{false};
  if ((year % 4 == 0 && year % 100 != 0) || (year % 400 == 0)) {
    leap = true;
  }

  // Equivalently, initialize leap directly:
  // bool leap{(year % 4 == 0 && year % 100 != 0) || (year % 400 == 0)};

  if (leap) {
    std::cout << std::format("{} is a leap year\n", year);
  } else {
    std::cout << std::format("{} is a common year\n", year);
  }

  return 0;
}
