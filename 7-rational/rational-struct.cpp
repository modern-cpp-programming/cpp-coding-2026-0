#include <iostream>

struct Rational {
  int num;
  int den;
};

Rational add(Rational lhs, Rational rhs) {
  return {
    lhs.num * rhs.den + rhs.num * lhs.den,
    lhs.den * rhs.den
  };
}

int main() {
  Rational r1{1, 2};
  Rational r2{3, 4};

  Rational r3{add(r1, r2)};

  std::cout << r3.num << '/' << r3.den << '\n';
}
