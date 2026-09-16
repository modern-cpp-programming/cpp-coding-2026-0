// File: ub-uninitialized-value.cpp

#include <iostream>

int main() {
  int age;
  std::cout << "Your age is " << age << "\n";  // use the value of an uninitialized variable

  return 0;
}
