// File: declare-inside.cpp
// Way 2: years is declared inside each branch of the if statement.
// No leakage, but the two branches cannot share one variable.

#include <format>
#include <iostream>

int main() {
  int age{};
  std::cin >> age;

  if (age >= 18) {
    int years = age - 18;  // visible only in this branch
    std::cout << std::format("adult ({} year(s))\n", years);
  } else {
    int years = 18 - age;  // not visible here, so it is recomputed
    std::cout << std::format("adult in {} year(s)\n", years);
  }

  return 0;
}
