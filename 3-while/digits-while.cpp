// File: digits-while.cpp
#include <iostream>

int main() {
    int n{};
    std::cin >> n;

    int count{0};
    if (n == 0) {
        count = 1;   // special case: 0 has 1 digit
    } else {
        while (n > 0) {
            ++count;
            n /= 10;
        }
    }

    std::cout << "Number of digits: " << count << '\n';
    return 0;
}