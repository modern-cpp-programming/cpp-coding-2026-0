// File: josephus.cpp
#include <format>
#include <iostream>
#include <vector>

int main() {
    int n{};
    int k{};
    std::cin >> n >> k;

    std::vector<bool> alive(n, true);   // n people, all initially in the circle
    int remaining{n};
    int index{0};
    int count{0};

    while (remaining > 1) {
        if (alive.at(index)) {
            ++count;
            if (count == k) {
                alive.at(index) = false;   // this person leaves the circle
                --remaining;
                count = 0;                 // restart counting from 1
            }
        }
        index = (index + 1) % n;           // move to the next person in the circle
    }

    // find the only person still in the circle
    int i{0};
    while (i < n) {
        if (alive.at(i)) {
            std::cout << std::format("Last remaining person: {}\n", i + 1);
            break;
        }
        ++i;
    }

    return 0;
}