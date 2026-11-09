#include <cassert>
#include <iostream>
#include <numeric>
#include <stdexcept>
#include <vector>

class Rational {
public:
  Rational() : num_{0}, den_{1} {}

  Rational(int num, int den) : num_{num}, den_{den} {
    normalize();
  }

  int num() const {
    return num_;
  }

  int den() const {
    return den_;
  }

  double to_double() const {
    return static_cast<double>(num_) / static_cast<double>(den_);
  }

  Rational reciprocal() const {
    return {den_, num_};
  }

  Rational& operator+=(const Rational& rhs) {
    const int new_num{num_ * rhs.den_ + rhs.num_ * den_};
    const int new_den{den_ * rhs.den_};
    num_ = new_num;
    den_ = new_den;
    normalize();
    return *this;
  }

  Rational& operator*=(const Rational& rhs) {
    const int new_num{num_ * rhs.num_};
    const int new_den{den_ * rhs.den_};
    num_ = new_num;
    den_ = new_den;
    normalize();
    return *this;
  }

  friend bool operator==(const Rational&, const Rational&) = default;

private:
  void normalize() {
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

  int num_;
  int den_;
};

Rational operator+(Rational lhs, const Rational& rhs) {
  lhs += rhs;
  return lhs;
}

Rational operator*(Rational lhs, const Rational& rhs) {
  lhs *= rhs;
  return lhs;
}

std::ostream& operator<<(std::ostream& os, const Rational& r) {
  return os << r.num() << '/' << r.den();
}

int main() {
  const Rational a{1, 2};
  const Rational b{3, 4};
  const Rational expected_sum{5, 4};
  const Rational expected_product{3, 8};

  std::cout << "a + b = " << a + b << '\n';
  std::cout << "a * b = " << a * b << '\n';
  std::cout << "a as a double = " << a.to_double() << '\n';

  assert((a + b) == expected_sum);
  assert((a * b) == expected_product);

  // Both spellings denote 1/2, so the invariant makes them compare equal.
  assert(a == Rational(2, 4));

  Rational r1{1, 2};
  Rational r2{r1};
  const Rational step{3, 4};
  r2 += step;
  assert(r1 == a);
  std::cout << r1 << ' ' << r2 << '\n';

  std::vector<Rational> values{a, b, a + b};
  for (const Rational& r : values) {
    std::cout << r << '\n';
  }

  std::cout << std::boolalpha << (a == Rational{2, 4}) << '\n';
}
