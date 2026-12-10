#include <cstddef>
#include <iostream>
#include <utility>

#include "mini-vector-push-emplace.h"

int main() {
  MiniVector values;

  int number{10};
  values.push_back(number);
  values.push_back(20);

  int& last{values.emplace_back(30)};
  last = 31;

  values.emplace_back();
  values.push_back(std::move(number));

  for (std::size_t i{0}; i < values.size(); ++i) {
    std::cout << values[i] << ' ';
  }
  std::cout << '\n';

  std::cout << "number after move: " << number << '\n';
  std::cout << "size = " << values.size()
            << ", capacity = " << values.capacity() << '\n';
}
