#include <iostream>
#include <string>
#include <type_traits>
#include <utility>

#include "mini-vector.h"

static_assert(std::is_same_v<MiniVector<int>::value_type, int>);
static_assert(std::is_same_v<MiniVector<int>::iterator, int*>);

int main() {
  MiniVector<std::string> names;
  names.reserve(1);

  std::string ada{"Ada"};
  names.push_back(ada);
  names.push_back(std::move(ada));
  names.emplace_back("Bjarne");

  for (const std::string& name : names) {
    std::cout << name << ' ';
  }
  std::cout << '\n';

  std::cout << "ada.empty() = " << std::boolalpha << ada.empty() << '\n';
  std::cout << "size = " << names.size()
            << ", capacity = " << names.capacity() << '\n';
}
