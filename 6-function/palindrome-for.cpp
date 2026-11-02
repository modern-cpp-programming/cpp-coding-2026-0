// File: palindrome-for.cpp
#include <format>
#include <iostream>
#include <string>

int main() {
  std::string s{};
  std::cin >> s;

  bool is_palindrome{true};
  for (std::size_t left{0}, right{s.size() - 1}; left < right; ++left, --right) {
    if (s.at(left) != s.at(right)) {
      is_palindrome = false;
      break;
    }
  }

  if (is_palindrome) {
    std::cout << std::format("{} is a palindrome.\n", s);
  } else {
    std::cout << std::format("{} is not a palindrome.\n", s);
  }

  return 0;
}
