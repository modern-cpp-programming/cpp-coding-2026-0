// File: binary-search-array.cpp

#include <array>
#include <format>
#include <iostream>

int main() {
    constexpr std::array<int, 10> dictionary{1, 1, 2, 3, 5, 8, 13, 21, 34, 55};

    int key{};
    std::cin >> key;

    int low{0};
    int high{static_cast<int>(dictionary.size()) - 1};

    int index{-1};  // -1: sentinel for "not found" (never a valid index)
    while (low <= high) {
        int mid{low + (high - low) / 2};

        if (key > dictionary.at(mid)) {
            low = mid + 1;
        } else if (key < dictionary.at(mid)) {
            high = mid - 1;
        } else {  // key == dictionary.at(mid)
            index = mid;
            break;  // what if `break` is removed? see Section 7.2.2
        }
    }

    if (index == -1) {
        std::cout << "Not found!\n";
    } else {
        std::cout << std::format("The index of {} is {}.\n", key, index);
    }

    return 0;
}