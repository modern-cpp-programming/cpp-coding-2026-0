#include <iostream>
#include <string>

int main() {
  std::string message{"hello"};

  message += ", world";
  message += '!';
  message += std::string{" done"};
  std::cout << message << '\n';

  const std::string greeting{"hi"};
  std::cout << (greeting + ", there") << '\n';
  std::cout << ("say " + greeting) << '\n';
}
