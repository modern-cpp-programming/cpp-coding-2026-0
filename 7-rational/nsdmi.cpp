#include <iostream>
#include <numeric>
#include <stdexcept>

class Rational {
public:
  Rational() = default;                                  // 两个成员都取声明处的默认值
  Rational(int num, int den) : num_{num}, den_{den} {     // 值与参数有关，走初始化列表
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
  int num_{0};   // 与参数无关的默认值：写在声明处
  int den_{1};   // 与参数无关的默认值：写在声明处
};

int main() {
  Rational a;
  std::cout << a.num() << '/' << a.den() << '\n';   // 两个成员都用了声明处的值

  Rational b{7, 2};
  std::cout << b.num() << '/' << b.den() << '\n';   // den_ 由列表覆盖成 2
}
