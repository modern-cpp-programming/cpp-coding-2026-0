// File: days-of-month-verbose.cpp
// Print how many days a given month has.

#include <format>
#include <iostream>

int main() {
  int year{};
  int month{};
  std::cin >> year >> month; // We assume that 1 <= month <= 12.

  bool leap{
      (year % 4 == 0 && year % 100 != 0) ||
      (year % 400 == 0)
  };
      
  int days{};
  switch (month) {
    case 1:
      days = 31;
      break;
    case 2:
      days = leap ? 29 : 28;
      break;
    case 3:
      days = 31;
      break;
    case 4:
      days = 30;
      break;
    case 5:
      days = 31;
      break;
    case 6:
      days = 30;
      break;
    case 7:
      days = 31;
      break;
    case 8:
      days = 31;
      break;
    case 9:
      days = 30;
      break;
    case 10:
      days = 31;
      break;
    case 11:
      days = 30;
      break;
    case 12:
      days = 31;
  }

  std::cout << std::format(
      "{}/{} has {} days\n", year, month, days);

  return 0;
}
