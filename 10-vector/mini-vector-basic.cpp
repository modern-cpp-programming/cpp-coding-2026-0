#include <cstddef>
#include <iostream>
#include <utility>

#include "mini-vector-basic.h"

void print(const MiniVector& values) {
  for (std::size_t i{0}; i < values.size(); ++i) {
    std::cout << values[i] << ' ';
  }
  std::cout << '\n';
}

int main() {
  MiniVector first;
  first.push_back(10);
  first.push_back(20);
  first.push_back(30);
  print(first);

  MiniVector second{first};
  second[1] = 99;
  print(first);
  print(second);

  MiniVector third{std::move(first)};
  print(third);
  std::cout << "first.empty() = " << std::boolalpha << first.empty() << '\n';
  std::cout << "third.size()  = " << third.size() << '\n';
}
