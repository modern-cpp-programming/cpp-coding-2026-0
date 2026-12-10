#include <iostream>

#include "mini-vector-decl.h"
#include "rational.h"

int main() {
  MiniVector<Rational> fractions;
  fractions.push_back(Rational{1, 2});

  std::cout << "size = " << fractions.size() << '\n';
}
