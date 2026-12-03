#include <iostream>
#include <string>

int main() {
  std::string text{"alpha"};

  text = std::string{"beta"};
  std::cout << "from string:   " << text << '\n';

  text = "gamma";
  std::cout << "from c string: " << text << '\n';

  text = 'x';
  std::cout << "from char:     " << text << '\n';

  text = {'d', 'e', 'l', 't', 'a'};
  std::cout << "from list:     " << text << '\n';
}
