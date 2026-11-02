// File: print-pyramid-function.cpp

#include <iostream>

void print_chars(char ch, int count) {
  for (int i{0}; i < count; ++i) {
    std::cout << ch;
  }
}

void print_pyramid(int lines) {
  for (int line{1}; line <= lines; ++line) {
    print_chars(' ', lines - line);  // leading spaces
    print_chars('*', 2 * line - 1);  // stars
    std::cout << '\n';
  }
}

int main() {
  int lines{};
  std::cin >> lines;

  print_pyramid(lines);

  return 0;
}
