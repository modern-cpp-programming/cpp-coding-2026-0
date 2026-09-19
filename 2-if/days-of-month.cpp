// File: days-of-month.cpp
// Print how many days a given month has.
// Demonstrates fall-through and block scope in a switch statement.

#include <format>
#include <iostream>

int main() {
  int year{};
  int month{};

  // We assume that 1 <= month <= 12.
  std::cin >> year >> month;

  int days{};

  switch (month) {
    case 2: {
      bool leap{
          (year % 4 == 0 && year % 100 != 0) ||
          (year % 400 == 0)
      };

      days = leap ? 29 : 28;
      break;
    }

    case 4:
    case 6:
    case 9:
    case 11:
      days = 30;
      break;

    default:
      days = 31;
      break;
  }

  std::cout << std::format(
      "{}/{} has {} days\n", year, month, days);

  return 0;
}
