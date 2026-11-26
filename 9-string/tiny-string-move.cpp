#include <iostream>
#include <utility>
#include "tiny-string-move.h"

int main() {
  TinyString first{"A long message"};
  TinyString second{std::move(first)};

  std::cout << "second: " << second.c_str() << '\n';
  std::cout << "first size after move: " << first.size() << '\n';
  std::cout << "first text after move: " << first.c_str() << '\n';

  TinyString third{"temporary"};
  third = std::move(second);

  std::cout << "third: " << third.c_str() << '\n';
  std::cout << "second size after move: " << second.size() << '\n';
}
