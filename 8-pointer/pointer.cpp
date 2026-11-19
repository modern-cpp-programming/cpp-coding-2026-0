#include <iostream>

int main() {
  // Sentence 1: a variable has its type, value, and address.
  int radius_1{100};
  std::cout << "radius_1 = " << radius_1 << '\n';
  std::cout << "&radius_1 = " << static_cast<const void*>(&radius_1) << '\n';

  // Sentence 2: the same variable appears as an lvalue or an rvalue.
  radius_1 = 200;                     // lvalue on the left of =
  int squared{radius_1 * radius_1};   // rvalue conversion on the right
  std::cout << "squared = " << squared << '\n';

  // Sentence 3: a pointer is a variable that contains the address of a variable.
  int* ptr_radius_1{&radius_1};
  std::cout << "ptr_radius_1 = "
            << static_cast<const void*>(ptr_radius_1) << '\n';
  std::cout << "&ptr_radius_1 = "
            << static_cast<const void*>(&ptr_radius_1) << '\n';

  int radius_2{1000};
  int* ptr_radius_2{&radius_2};
  ptr_radius_1 = ptr_radius_2;        // rebind: write the pointer variable itself

  // Sentence 4: *ptr can occur in any context where var could.
  *ptr_radius_1 = 300;                // as an lvalue: write through the pointer
  std::cout << "radius_2 = " << radius_2 << '\n';
  int doubled{2 * (*ptr_radius_1)};   // as an rvalue: read through the pointer
  std::cout << "doubled = " << doubled << '\n';

  // A pointer variable is itself an object, so another pointer can point to it.
  int** pp{&ptr_radius_2};
  std::cout << "**pp = " << **pp << '\n';
}
