#include <cstddef>
#include <iostream>
#include <string>

void show_first(const std::string& text) {
  std::cout << "read only: " << text[0] << '\n';
}

int main() {
  std::string text{"Modern C++"};

  std::cout << "before: " << text << '\n';
  text[0] = 'm';
  std::cout << "after:  " << text << '\n';

  show_first(text);

  const std::size_t size{text.size()};
  std::cout << "size: " << size << '\n';
  std::cout << "text[size]: [" << text[size] << "]\n";
  std::cout << std::boolalpha
            << "text[size] is the null terminator: "
            << (text[size] == '\0') << '\n';
}
