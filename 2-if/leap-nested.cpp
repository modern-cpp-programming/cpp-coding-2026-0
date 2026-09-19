// File: leap-nested.cpp
// The same logic as leap-elseif.cpp, but written with nested if-else
// instead of the else-if chain.

#include <format>
#include <iostream>

int main() {
  int year{};
  std::cin >> year;

  bool leap{false};
  if (year % 400 == 0) {
    leap = true;
  } else {
    if (year % 100 == 0) {
      leap = false;
    } else {
      if (year % 4 == 0) {
        leap = true;
      } else {
        leap = false;
      }
    }
  }

  if (leap) {
    std::cout << std::format("{} is a leap year\n", year);
  } else {
    std::cout << std::format("{} is a common year\n", year);
  }

  return 0;
}
