// File: palindrome.cpp
#include <format>
#include <iostream>
#include <string>

int main() {
    std::string s{};
    std::cin >> s;

    std::size_t left{0};
    std::size_t right{s.size() - 1};   // s is not empty, so no underflow here
    bool isPalindrome{true};

    while (left < right) {
        if (s.at(left) != s.at(right)) {
            isPalindrome = false;
            break;
        }
        ++left;
        --right;
    }

    if (isPalindrome) {
        std::cout << std::format("{} is a palindrome.\n", s);
    } else {
        std::cout << std::format("{} is not a palindrome.\n", s);
    }

    return 0;
}