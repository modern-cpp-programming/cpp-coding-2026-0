#include <iostream>
#include <string>

int main() {
  std::string first{"Modern C++"};
  std::string second{first};

  second[0] = 'm';

  std::cout << "first : " << first << '\n';
  std::cout << "second: " << second << '\n';
}
