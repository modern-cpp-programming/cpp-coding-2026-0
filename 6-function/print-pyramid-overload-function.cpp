// File: print-pyramid-overload-function.cpp

#include <iostream>

void print_chars(char ch, int count) {
  for (int i{0}; i < count; ++i) {
    std::cout << ch;
  }
}

void print_pyramid(int lines, char symbol) {
  for (int line{1}; line <= lines; ++line) {
    print_chars(' ', lines - line);     // leading spaces
    print_chars(symbol, 2 * line - 1);  // symbols
    std::cout << '\n';
  }
}

void print_pyramid(int lines) {  // overload: single-argument version
  print_pyramid(lines, '*');     // delegate to the two-argument version
}

int main() {
  int lines{};
  std::cin >> lines;

  print_pyramid(lines);        // prints a pyramid of '*'
  print_pyramid(lines, '#');   // prints a pyramid of '#'

  return 0;
}
