#include <iostream>

#include "mini-vector-extern.h"

int main() {
  MiniVector<Rational> fractions;
  fractions.emplace_back(1, 2);

  std::cout << "size = " << fractions.size() << '\n';
}
