// File: is-prime-function.cpp

#include <format>
#include <iostream>

bool is_prime(int n) {
  if (n < 2) {
    return false;
  }
  for (int divisor{2}; divisor <= n / divisor; ++divisor) {
    if (n % divisor == 0) {
      return false;  // early return: a factor is found
    }
  }
  return true;
}

int main() {
  int n{};
  std::cin >> n;

  int count{0};
  for (int i{2}; i <= n; ++i) {
    if (is_prime(i)) {
      std::cout << i << ' ';
      ++count;
    }
  }
  std::cout << '\n';
  std::cout << std::format("count = {}\n", count);

  return 0;
}
