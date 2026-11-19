#include <cstddef>
#include <iostream>

int main() {
  int arr[5]{1, 2, 3, 4, 5};

  // Sentence 5: in expressions, the array name is synonymous with
  // the address of its first element.
  int* p{arr};
  std::cout << (p == &arr[0]) << ' '
            << (arr + 2 == &arr[2]) << '\n';

  // Subscripting and pointer arithmetic are the same operation.
  std::cout << *(arr + 2) << ' ' << arr[2] << ' ' << 2[arr] << '\n';

  // Pointer minus pointer gives the number of elements between them.
  std::ptrdiff_t distance{(arr + 4) - arr};
  std::cout << distance << '\n';

  // Sentence 6: arr[i] is an lvalue, so it can appear on the left of =.
  arr[2] = 30;
  std::cout << arr[2] << '\n';

  // Sentence 7: the array name is NOT a variable (an unmodifiable lvalue).
  // arr = arr + 2;  // error: incompatible types in assignment of 'int*'
  // arr++;          // error: lvalue required as increment operand
}
