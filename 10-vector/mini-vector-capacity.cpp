#include <cstdint>
#include <iostream>

#include "mini-vector-capacity.h"

int main() {
  MiniVector values;
  for (int value{1}; value <= 5; ++value) {
    values.push_back(value * 10);
    std::cout << "size = " << values.size()
              << ", capacity = " << values.capacity() << '\n';
  }

  MiniVector numbers;
  numbers.push_back(10);
  numbers.push_back(20);

  const std::uintptr_t before{reinterpret_cast<std::uintptr_t>(&numbers[0])};
  numbers.push_back(30);
  const std::uintptr_t after{reinterpret_cast<std::uintptr_t>(&numbers[0])};
  std::cout << "same storage: " << std::boolalpha << (before == after) << '\n';
  std::cout << "values[0] = " << numbers[0] << '\n';
}
