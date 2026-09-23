// File: euclid-while-decl-wrong.cpp
#include <algorithm>
#include <iostream>

int main() {
    int a{};
    int b{};
    std::cin >> a >> b;

    while (int d{std::min(a, b)}) {
        if (a % d == 0 && b % d == 0) {
            std::cout << "gcd: " << d << '\n';
            break;
        }
        --d;
    }

    return 0;
}