#include <iostream>
#include <span>
#include <vector>

void print_values(std::span<const int> values) {
  for (int value : values) {
    std::cout << value << ' ';
  }
  std::cout << '\n';
}

int main() {
  std::vector<int> numbers{10, 20, 30};
  print_values(numbers);

  int values[2]{40, 50};
  print_values(values);

  print_values(std::span{numbers}.first(2));
}
