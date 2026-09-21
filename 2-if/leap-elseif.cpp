// File: leap-elseif.cpp

#include <format>
#include <iostream>

int main() {
  int year{};
  std::cin >> year;

  bool leap{false};
  if (year % 4 != 0) {
    leap = false;
  } else if (year % 100 != 0) {
    leap = true;  // year % 4 == 0 and year % 100 != 0
  } else if (year % 400 != 0) {
    leap = false;
  } else {
    leap = true;  // year % 400 == 0
  }

  if (leap) {
    std::cout << std::format("{} is a leap year\n", year);
  } else {
    std::cout << std::format("{} is a common year\n", year);
  }

  return 0;
}
