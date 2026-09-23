// File: euclid.cpp
#include <iostream>

int main() {
    int a{};
    int b{};
    std::cin >> a >> b;

    while (b != 0) {
        int r{a % b};
        a = b;
        b = r;
    }

    std::cout << "gcd: " << a << '\n';
    return 0;
}