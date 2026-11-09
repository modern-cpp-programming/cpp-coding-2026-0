#include <iostream>
#include <numeric>
#include <stdexcept>

class Rational {
public:
  Rational() : num_{0}, den_{1} {}

  Rational(int num, int den) : num_{num}, den_{den} {
    if (den_ == 0) {
      throw std::invalid_argument{"zero denominator"};
    }
    if (den_ < 0) {
      num_ = -num_;
      den_ = -den_;
    }
    const int g{std::gcd(num_, den_)};
    if (g > 1) {
      num_ /= g;
      den_ /= g;
    }
  }

  int num() const {
    return num_;
  }

  int den() const {
    return den_;
  }

private:
  int num_;
  int den_;
};

Rational add(const Rational& lhs, const Rational& rhs) {
  return {
    lhs.num() * rhs.den() + rhs.num() * lhs.den(),
    lhs.den() * rhs.den()
  };
}

void print(const Rational& r) {
  std::cout << r.num() << '/' << r.den() << '\n';
}

int main() {
  Rational r1{1, 2};
  Rational r2{3, 4};

  Rational r3{add(r1, r2)};
  print(r3);

  Rational r4{add(r3, r2)};
  print(r4);

  try {
    Rational bad{1, 0};
    print(bad);
  } catch (const std::invalid_argument& e) {
    std::cout << "rejected: " << e.what() << '\n';
  }
}
