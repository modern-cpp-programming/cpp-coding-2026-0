#include <compare>
#include <iostream>
#include <string>
#include <type_traits>

int main() {
  const std::string a{"apple"};
  const std::string b{"banana"};
  const std::string c{"Apple"};

  std::cout << std::boolalpha
            << "(a <=> b) < 0: " << ((a <=> b) < 0) << '\n'
            << "(a == b):      " << (a == b) << '\n'
            << "(a < b):       " << (a < b) << '\n'
            << "(c < a):       " << (c < a) << '\n'
            << "type of a <=> b is std::strong_ordering: "
            << std::is_same_v<decltype(a <=> b), std::strong_ordering> << '\n';
}
