#include <iostream>
#include <string>
#include <string_view>

void print_line(std::string_view text) {
  std::cout << "[" << text << "]\n";
}

int main() {
  std::string message{"hello"};
  const char* raw{"world"};
  print_line(message);
  print_line(raw);
  print_line("again");
}
