#include <iostream>

#include "rational.h"
#include "rational-print.h"

void print_rational(const Rational& value) {
  std::cout << value.num() << '/' << value.den() << '\n';
}
