#include <iostream>

#include "mini-vector.h"
#include "rational.h"
#include "rational-print.h"

int main() {
  MiniVector<Rational> fractions;
  fractions.emplace_back(1, 2);
  fractions.emplace_back(1, 3);
  fractions.emplace_back(3, 4);

  for (const Rational& value : fractions) {
    print_rational(value);
  }

  std::cout << "size = " << fractions.size()
            << ", capacity = " << fractions.capacity() << '\n';
}
