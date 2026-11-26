#include <iostream>
#include <string>

void print_line(std::string text) {
  std::cout << "[" << text << "]\n";
}

int main() {
  std::string message{"hello"};
  print_line(message);
  print_line("world");
}
