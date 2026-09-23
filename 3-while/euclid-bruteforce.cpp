// File: euclid-bruteforce.cpp
#include <algorithm>
#include <iostream>

int main() {
    int a{};
    int b{};
    std::cin >> a >> b;

    int d{std::min(a, b)};
    while (d >= 1) {
        if (a % d == 0 && b % d == 0) {
            break;   // d is a common divisor
        }
        --d;
    }

    std::cout << "gcd: " << d << '\n';
    return 0;
}