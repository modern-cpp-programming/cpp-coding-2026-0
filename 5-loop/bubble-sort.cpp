// File: bubble-sort.cpp
#include <iostream>
#include <vector>

int main() {
  // Read an unknown number of integers until EOF.
  int value{};
  std::vector<int> numbers;
  while (std::cin >> value) {
    numbers.push_back(value);
  }

  int len{static_cast<int>(numbers.size())};

  // Bubble sort.
  for (int i{0}; i < len - 1; ++i) {
    // Move the i-th largest element to position len - i - 1.
    for (int j{0}; j < len - i - 1; ++j) {
      if (numbers[j] > numbers[j + 1]) {
        // Swap the two neighbouring elements.
        int temp{numbers[j]};
        numbers[j] = numbers[j + 1];
        numbers[j + 1] = temp;
      }
    }
  }

  // Print the sorted array.
  for (int x : numbers) {
    std::cout << x << ' ';
  }
  std::cout << '\n';
}
