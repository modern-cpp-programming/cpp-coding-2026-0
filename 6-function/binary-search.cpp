// File: binary-search.cpp

#include <format>
#include <iostream>

int main() {
  const int dict[]{1, 1, 2, 3, 5, 8, 13, 21, 34, 55};

  int key{};
  std::cin >> key;

  int low{0};
  int high{sizeof(dict) / sizeof(dict[0]) - 1};

  int index{-1};  // -1: sentinel for "not found" (never a valid index)
  while (low <= high) {
    int mid{(low + high) / 2};

    if (key > dict[mid]) {
      low = mid + 1;
    } else if (key < dict[mid]) {
      high = mid - 1;
    } else {  // key == dict[mid]
      index = mid;
      break;  // important!
    }
  }

  if (index == -1) {
    std::cout << "Not found!\n";
  } else {
    std::cout << std::format("The index of {} is {}.\n", key, index);
  }

  return 0;
}