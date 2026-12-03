// File: binary-insertion-sort.cpp
#include <format>
#include <iostream>
#include <random>
#include <vector>

int main() {
  int size{};
  std::cin >> size;

  // We assume that size >= 1.
  std::vector<int> numbers(size);

  // Fill the array with random integers in [0, 10).
  std::mt19937 gen{std::random_device{}()};
  std::uniform_int_distribution<int> dist{0, 9};
  for (int i{0}; i < size; ++i) {
    numbers[i] = dist(gen);
  }

  // Print the original array.
  for (int i{0}; i < size; ++i) {
    std::cout << numbers[i] << ' ';
  }
  std::cout << '\n';

  // Binary insertion sort.
  for (int i{1}; i < size; ++i) {
    int key{numbers[i]};

    // Find the rightmost position for key by binary search.
    int low{0};
    int high{i - 1};
    while (low <= high) {
      int mid{(low + high) / 2};
      if (numbers[mid] <= key) {
        low = mid + 1;
      } else {  // numbers[mid] > key
        high = mid - 1;
      }
    }

    // Move elements greater than key one position to the right.
    for (int j{i - 1}; j >= low; --j) {
      numbers[j + 1] = numbers[j];
    }

    // Put key at position low.
    numbers[low] = key;
  }

  // Print the sorted array.
  for (int i{0}; i < size; ++i) {
    std::cout << numbers[i] << ' ';
  }
  std::cout << '\n';
}
