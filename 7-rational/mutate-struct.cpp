#include <iostream>

struct Rational {
  int num;
  int den;
};

void print(const Rational& r) {
  std::cout << r.num << '/' << r.den << '\n';
}

int main() {
  Rational r{1, 2};
  print(r);

  // Same value, different representation: the members are now unreduced.
  r.num *= 2;
  r.den *= 2;
  print(r);

  // The type has no way to reject this.
  r.den = 0;
  print(r);
}
