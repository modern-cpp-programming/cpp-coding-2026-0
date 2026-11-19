#include <iostream>

class Rational {
 public:
  Rational(int num, int den) : num_{num}, den_{den} {}

  // Inside a member function, `this` is a pointer to the current object.
  Rational& set_num(int num) {
    this->num_ = num;   // explicit spelling: (*this).num_ = num
    return *this;       // *this is the current object itself
  }

  Rational& set_den(int den) {
    den_ = den;
    return *this;
  }

  int num() const { return num_; }
  int den() const { return den_; }

 private:
  int num_;
  int den_;
};

int main() {
  Rational r{1, 2};
  r.set_num(3).set_den(4);  // chaining works because each setter returns *this
  std::cout << r.num() << '/' << r.den() << '\n';
}
