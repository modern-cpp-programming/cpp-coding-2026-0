// File: next-day.cpp
// Input a date (year month day), print the next day's date.
// Functions have not been introduced yet, so all logic is in main().

#include <format>
#include <iostream>

int main() {
  int year{};
  int month{};
  int day{};
  std::cin >> year >> month >> day;

  // Days in the current month: an if-else chain
  // (the same problem is solved with switch in Section 7.2)
  bool leap{(year % 4 == 0 && year % 100 != 0) || (year % 400 == 0)};
  int days{};
  if (month == 2) {
    days = leap ? 29 : 28;
  } else if (month == 4 || month == 6 || month == 9 || month == 11) {
    days = 30;
  } else {
    days = 31;
  }

  // Validate the date before advancing
  if (month < 1 || month > 12 || day < 1 || day > days) {
    std::cout << std::format("invalid date\n");
    return 0;
  }

  // Advance to the next day: roll over the month first, then the year
  day += 1;
  if (day > days) {
    day = 1;
    month += 1;
  }
  if (month > 12) {
    month = 1;
    year += 1;
  }

  std::cout << std::format("{}-{}-{}\n", year, month, day);
  return 0;
}
