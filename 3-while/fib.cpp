// File: fib.cpp
#include <format>
#include <iostream>

int main() {
    int n{};
    std::cin >> n;

    int pre_fib{0};     // F(0)
    int cur_fib{1};     // F(1)
    int count{0};       // how many numbers have been computed

    while (count < n) {
        int next_fib{pre_fib + cur_fib};  // the next Fibonacci number
        pre_fib = cur_fib;                // move the window forward
        cur_fib = next_fib;
        ++count;
    }

    std::cout << std::format("F({}) = {}\n", n, pre_fib);
    return 0;
}