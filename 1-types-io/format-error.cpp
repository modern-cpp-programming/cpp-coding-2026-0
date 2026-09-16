// File: format-error.cpp

#include <format>
#include <iostream>

int main() {
  // (format-error-1)
  int c_score{59};
  // 格式字符串中有两个 {}，但只提供了一个参数：编译错误
  // std::cout << std::format("c_score = {}\nc_score = {}", c_score);

  // (format-error-2)
  int secret{42};
  // {} 默认按整数输出；若写成 {:.2f}，类型不匹配：编译错误
  // std::cout << std::format("secret = {:.2f}", secret);

  // (format-error-3)
  double pi{3.14159};
  // {:d} 要求整数，而 pi 是 double：编译错误
  // std::cout << std::format("pi = {:d}", pi);

  return 0;
}
