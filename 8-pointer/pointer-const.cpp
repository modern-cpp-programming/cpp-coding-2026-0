#include <iostream>

int main() {
  int var_1{10};

  int* ptr_1{&var_1};
  *ptr_1 = 20;        // writing through int* is allowed
  ptr_1 = nullptr;    // and the pointer itself can be rebound

  int var_2{30};

  // Pointer to const: the pointee is read-only through this pointer.
  const int* ptr_to_const{&var_2};
  // *ptr_to_const = 40;  // error: assignment of read-only location
  ptr_to_const = &var_1;  // rebinding the pointer itself is still allowed
  std::cout << *ptr_to_const << '\n';  // reading through it is still allowed

  // const pointer: the pointer itself cannot be rebound.
  int* const const_ptr{&var_2};
  *const_ptr = 40;    // writing through it is still allowed
  // const_ptr = &var_1;  // error: assignment of read-only variable 'const_ptr'

  // A const object can only be addressed by a pointer-to-const.
  const int immutable{99};
  const int* p_readonly{&immutable};
  // int* p_writable{&immutable};  // error: invalid conversion from 'const int*'
  //                               //        to 'int*'

  // const pointer to const: neither rebinding nor writing is allowed.
  const int* const both{&var_2};

  std::cout << var_1 << ' ' << var_2 << ' ' << *p_readonly << ' '
            << *both << '\n';
}
