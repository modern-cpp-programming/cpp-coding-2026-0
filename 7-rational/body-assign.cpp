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

  int num() const { return num_; }
  int den() const { return den_; }

private:
  int num_;
  int den_;
};

int main() {
  Rational r;
  std::cout << r.num() << '/' << r.den() << '\n';   // 赋值之前：默认构造出来的 0/1

  r = Rational{3, 6};
  std::cout << r.num() << '/' << r.den() << '\n';   // 赋值之后：被覆盖成 1/2
}
