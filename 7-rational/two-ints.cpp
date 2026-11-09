#include <iostream>

void add(
  int a_num, int a_den, int b_num, int b_den,
  int& sum_num, int& sum_den) {
  sum_num = a_num * b_den + b_num * a_den;
  sum_den = a_den * b_den;
}

int main() {
  int r1_num{1};
  int r1_den{2};
  int r2_num{3};
  int r2_den{4};

  // Two more pairs exist only to receive the output parameters.
  int r3_num{};
  int r3_den{};
  int r4_num{};
  int r4_den{};

  add(r1_num, r1_den, r2_num, r2_den, r3_num, r3_den);
  add(r3_num, r3_den, r2_num, r2_den, r4_num, r4_den);

  std::cout << r3_num << '/' << r3_den << '\n';
  std::cout << r4_num << '/' << r4_den << '\n';
}
