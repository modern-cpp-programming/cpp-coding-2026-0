// File: is-palindrome-ref-function.cpp

#include <format>
#include <iostream>
#include <string>

bool is_palindrome(const std::string& s) {  // pass by const reference
  for (int left{0}, right{static_cast<int>(s.size()) - 1}; left < right; ++left, --right) {
    if (s[left] != s[right]) {
      return false;
    }
  }
  return true;
}

int main() {
  std::string s;
  std::cin >> s;

  if (is_palindrome(s)) {
    std::cout << std::format("{} is a palindrome\n", s);
  } else {
    std::cout << std::format("{} is not a palindrome\n", s);
  }

  return 0;
}
