#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>

int main() {
  const std::string label{"line"};
  std::cout << std::setw(8) << label << "|\n";

  std::istringstream input{"alice 42 New York"};
  std::string name;
  int age{};
  std::string place;

  input >> name >> age >> place;
  std::cout << "name:  " << name << '\n'
            << "age:   " << age << '\n'
            << "place: [" << place << "]\n";

  std::istringstream empty{""};
  std::string word;
  empty >> word;
  std::cout << std::boolalpha
            << "empty >> word failed: " << empty.fail() << '\n';
}
