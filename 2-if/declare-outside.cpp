// File: declare-outside.cpp
// Way 1: years is declared outside the if statement.
// Its scope covers the rest of main(), which may cause misuse.

#include <format>
#include <iostream>

int main() {
  int age{};
  std::cin >> age;

  int years = age - 18;  // years means age - 18, not the age itself
  if (years >= 0) {
    std::cout << std::format("adult ({} year(s))\n", years);
  } else {
    std::cout << std::format("adult in {} year(s)\n", -years);
  }

  // A later check intends to test whether the age reaches 60,
  // but years is misused as if it were the age.
  if (years >= 60) {
    std::cout << std::format("senior\n");
  }

  return 0;
}
