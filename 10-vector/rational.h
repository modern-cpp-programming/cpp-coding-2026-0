#ifndef RATIONAL_H
#define RATIONAL_H

#include <numeric>
#include <stdexcept>

// Header form of the Rational class from the previous lecture: two int members
// and the (int, int) constructor the container examples fill elements with.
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

#endif  // RATIONAL_H
