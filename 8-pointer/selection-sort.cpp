#include <iostream>

constexpr int LEN{5};

void selection_sort(int* arr, int len);
int get_min_index(const int* arr, int begin, int end);
void swap_values(int* left, int* right);
void print(const int* arr, int len);

int main() {
  int numbers[LEN]{25, 78, 15, 23, 11};

  print(numbers, LEN);
  // &numbers[0] and numbers mean the same address when passed here.
  selection_sort(&numbers[0], LEN);
  print(numbers, LEN);
}

void selection_sort(int* arr, int len) {
  for (int i{0}; i < len; ++i) {
    int min_index{get_min_index(arr, i, len)};
    // &arr[i] is the same address as arr + i.
    swap_values(arr + i, arr + min_index);
  }
}

int get_min_index(const int* arr, int begin, int end) {
  int min{arr[begin]};
  int min_index{begin};
  for (int i{begin + 1}; i < end; ++i) {
    // arr[i] is equivalent to *(arr + i).
    if (arr[i] < min) {
      min = arr[i];
      min_index = i;
    }
  }
  return min_index;
}

void swap_values(int* left, int* right) {
  int temp{*left};
  *left = *right;
  *right = temp;
}

void print(const int* arr, int len) {
  for (int i{0}; i < len; ++i) {
    std::cout << arr[i] << ' ';
  }
  std::cout << '\n';
}
