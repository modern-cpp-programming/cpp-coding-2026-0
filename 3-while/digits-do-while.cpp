// File: digits-do-while.cpp
#include <iostream>

int main() {
    int n{};
    std::cin >> n;

    int count{0};
    do {
        ++count;
        n /= 10;
    } while (n > 0);

    std::cout << "Number of digits: " << count << '\n';
    return 0;
}