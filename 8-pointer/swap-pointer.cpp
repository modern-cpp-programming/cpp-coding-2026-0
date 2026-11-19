#include <iostream>

// WRONG: parameters are copies, so the swap dies with the function.
void wrong_swap(int left, int right) {
  int temp{left};
  left = right;
  right = temp;
}

// Pointers let the function reach the caller's own variables.
void swap_values(int* left, int* right) {
  int temp{*left};
  *left = *right;
  *right = temp;
}

int main() {
  int a{1};
  int b{2};

  wrong_swap(a, b);
  std::cout << a << ' ' << b << '\n';

  swap_values(&a, &b);
  std::cout << a << ' ' << b << '\n';
}
