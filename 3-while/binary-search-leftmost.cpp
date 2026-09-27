// File: binary-search-leftmost.cpp

#include <array>
#include <format>
#include <iostream>

int main() {
  const std::array<int, 10> dict{1, 1, 2, 3, 5, 8, 13, 21, 34, 55};

  int key{};
  std::cin >> key;

  int low{0};
  int high{static_cast<int>(dict.size()) - 1};

  int index{-1};  // sentinel: not found
  while (low <= high) {
    int mid{low + (high - low) / 2};

    if (key > dict.at(mid)) {
      low = mid + 1;
    } else if (key < dict.at(mid)) {
      high = mid - 1;
    } else {  // key == dict.at(mid)
      index = mid;
      high = mid - 1;  // keep searching for the leftmost key
    }
  }

  if (index == -1) {
    std::cout << "Not found!\n";
  } else {
    std::cout << std::format("The index of {} is {}.\n", key, index);
  }

  return 0;
}