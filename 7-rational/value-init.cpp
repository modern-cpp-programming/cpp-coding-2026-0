#include <iostream>

class RationalEncap {       // 第 3 章的封装版：只藏表示，还没有构造函数
public:
  int num() const { return num_; }
  int den() const { return den_; }

private:
  int num_;
  int den_;
};

class RationalCons {        // 4.2 的构造函数版：默认构造函数建立了不变量
public:
  RationalCons() : num_{0}, den_{1} {}

  int num() const { return num_; }
  int den() const { return den_; }

private:
  int num_;
  int den_;
};

int main() {
  RationalEncap a{};
  std::cout << a.num() << '/' << a.den() << '\n';

  RationalCons b{};
  std::cout << b.num() << '/' << b.den() << '\n';
}
