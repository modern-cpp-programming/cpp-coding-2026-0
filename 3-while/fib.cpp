// File: fib.cpp
// Compute the nth Fibonacci number.
// We assume that n >= 0 and all intermediate results fit in int.

#include <format>
#include <iostream>

int main() {
  int n{};
  std::cin >> n;

  int previous{0};  // F(0)
  int current{1};   // F(1)
  int index{0};

  while (index < n) {
    int next{previous + current};
    previous = current;
    current = next;
    ++index;
  }

  std::cout << std::format("F({}) = {}\n", n, previous);

  return 0;
}