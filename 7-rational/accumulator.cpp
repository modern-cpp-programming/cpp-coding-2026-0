#include <iostream>
#include <numeric>
#include <stdexcept>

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

  Rational& operator+=(const Rational& rhs) {
    const int new_num{num_ * rhs.den_ + rhs.num_ * den_};
    const int new_den{den_ * rhs.den_};
    num_ = new_num;
    den_ = new_den;
    normalize();
    return *this;
  }

private:
  void normalize() {
    if (den_ == 0) {
      throw std::invalid_argument{"zero denominator"};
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

class RationalAccumulator {
public:
  void add(const Rational& r) {
    sum_ += r;
  }

  const Rational& value() const {
    return sum_;
  }

  void reset() {
    sum_ = Rational{};
  }

private:
  Rational sum_{};
};

std::ostream& operator<<(std::ostream& os, const Rational& r) {
  return os << r.num() << '/' << r.den();
}

int main() {
  RationalAccumulator acc;
  acc.add(Rational{1, 2});
  acc.add(Rational{1, 3});
  acc.add(Rational{1, 4});

  std::cout << acc.value() << '\n';
}
