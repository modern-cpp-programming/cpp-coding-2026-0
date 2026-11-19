#include <iostream>

void selection_sort(int* arr, int len);
void print(const int* arr, int len);

int main() {
  int len{0};
  std::cout << "number of students: ";
  std::cin >> len;

  int* numbers{new int[len]};

  // WRONG: this early return skips delete[], so the array leaks.
  if (len > 100) {
    std::cout << "too many students\n";
    return 1;
  }

  for (int i{0}; i < len; ++i) {
    numbers[i] = 10 * i;
  }
  print(numbers, len);
  selection_sort(numbers, len);
  print(numbers, len);

  delete[] numbers;
}

void selection_sort(int* arr, int len) {
  for (int i{0}; i < len; ++i) {
    int min_index{i};
    for (int j{i + 1}; j < len; ++j) {
      if (arr[j] < arr[min_index]) {
        min_index = j;
      }
    }
    int temp{arr[i]};
    arr[i] = arr[min_index];
    arr[min_index] = temp;
  }
}

void print(const int* arr, int len) {
  for (int i{0}; i < len; ++i) {
    std::cout << arr[i] << ' ';
  }
  std::cout << '\n';
}
