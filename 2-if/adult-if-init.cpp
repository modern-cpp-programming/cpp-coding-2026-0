// File: adult-if-init.cpp
// Way 3: if statement with initializer (C++17).
// The scope of years covers the whole if-else statement,
// and ends right after it.

#include <format>
#include <iostream>

int main() {
  int age{};
  std::cin >> age;

  if (int years = age - 18; years >= 0) {
    std::cout << std::format("adult ({} year(s))\n", years);
  } else {
    std::cout << std::format("adult in {} year(s)\n", -years);
  }

  // years is not visible here any more; the following line
  // would not compile:
  // if (years >= 60) { ... }  // error: 'years' was not declared

  return 0;
}
