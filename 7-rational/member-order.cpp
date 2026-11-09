#include <iostream>

class Rational {
public:
  Rational() : den_{num_ + 1}, num_{0} {}   // 列表把 den_ 写在前、num_ 写在后

  int num() const { return num_; }
  int den() const { return den_; }

private:
  int num_;    // 声明顺序：num_ 在先
  int den_;
};

int main() {
  Rational r;
  std::cout << r.num() << '/' << r.den() << '\n';
}
