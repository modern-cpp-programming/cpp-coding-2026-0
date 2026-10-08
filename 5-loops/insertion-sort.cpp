// File: insertion-sort.cpp
#include <format>
#include <iostream>
#include <random>
#include <vector>

int main() {
  int size{};
  std::cin >> size;

  // We assume that size >= 1.
  // Store the numbers to be sorted.
  std::vector<int> numbers(size);

  // Fill the array with random integers in [0, 100).
  std::mt19937 gen{std::random_device{}()};
  std::uniform_int_distribution<int> dist{0, 99};
  for (int i{0}; i < size; ++i) {
    numbers[i] = dist(gen);
  }

  // Print the original array.
  for (int i{0}; i < size; ++i) {
    std::cout << numbers[i] << ' ';
  }
  std::cout << '\n';

  // Insertion sort.
  // numbers[0 .. i - 1] is already sorted.
  for (std::size_t i{1}; i < numbers.size(); ++i) {
    // Consider key, the i-th element.
    int key{numbers[i]};

    // j denotes the current empty position that waits for key.
    // Move elements greater than key one position to the right.
    std::size_t j{i};
    while (j > 0 && key < numbers[j - 1]) {
      numbers[j] = numbers[j - 1];
      --j;
    }

    // Put key into the empty position j.
    numbers[j] = key;
  }

  // Print the sorted array.
  for (int i{0}; i < size; ++i) {
    std::cout << numbers[i] << ' ';
  }
  std::cout << '\n';
}
