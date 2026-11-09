#include <iostream>

class Rational {
public:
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

int main() {
  Rational r;

  // r.num_ = 1;  // Error: num_ is private.
  std::cout << r.num() << '/' << r.den() << '\n';
}
