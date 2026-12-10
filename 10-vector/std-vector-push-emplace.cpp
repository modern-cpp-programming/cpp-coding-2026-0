#include <iostream>
#include <string>
#include <utility>
#include <vector>

int main() {
  std::vector<std::string> names;

  std::string ada{"Ada"};
  names.push_back(ada);
  std::cout << "after copy: " << ada << '\n';

  names.push_back(std::move(ada));
  std::cout << "after move: '" << ada << "'\n";

  names.emplace_back("Bjarne");

  for (const std::string& name : names) {
    std::cout << name << ' ';
  }
  std::cout << '\n';
}
