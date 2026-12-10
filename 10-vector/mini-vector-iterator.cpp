#include <algorithm>
#include <functional>
#include <iostream>
#include <iterator>
#include <type_traits>

#include "mini-vector-iterator.h"

static_assert(std::is_same_v<MiniVector::iterator, int*>);
static_assert(std::is_same_v<MiniVector::const_iterator, const int*>);

void print(const MiniVector& values) {
  for (const int& value : values) {
    std::cout << value << ' ';
  }
  std::cout << '\n';
}

int main() {
  MiniVector values;
  for (int value{1}; value <= 5; ++value) {
    values.push_back(value * 10);
  }

  int sum{0};
  for (int value : values) {
    sum += value;
  }
  std::cout << "sum = " << sum << '\n';

  std::sort(values.begin(), values.end(), std::greater<int>{});
  print(values);

  for (auto it{values.rbegin()}; it != values.rend(); ++it) {
    std::cout << *it << ' ';
  }
  std::cout << '\n';

  auto pos{std::find(values.begin(), values.end(), 30)};
  std::cout << "index of 30 = " << std::distance(values.begin(), pos) << '\n';
}
