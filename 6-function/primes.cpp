// File: primes.cpp

#include <iostream>

int main() {
  int n{};
  std::cin >> n;

  for (int i{2}; i <= n; i++) {
    bool is_prime{true};
    for (int j{2}; j <= i / j; j++) {  // avoid overflow: use division
      if (i % j == 0) {
        is_prime = false;
        break;
      }
    }
    if (is_prime) {
      std::cout << i << ' ';
    }
  }
  std::cout << '\n';

  return 0;
}
