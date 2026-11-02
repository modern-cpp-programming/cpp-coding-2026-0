// File: benchmark-pass-by-value.cpp
//
// Quantify the cost of passing a large std::string by value.
// The function bodies are deliberately trivial (just "a look" at the string),
// so that the measured difference is dominated by the copy itself.

#include <chrono>
#include <format>
#include <iostream>
#include <string>

char first_char_by_value(std::string s) {  // pass by value: copies the string
  return s.front();
}

char first_char_by_const_ref(const std::string& s) {  // no copy
  return s.front();
}

int main() {
  const std::size_t size{500'000};  // half a million characters
  const int reps{2'000};            // call each function this many times

  std::string text(size, 'a');

  std::cout << std::format("string size : {} characters\n", text.size());
  std::cout << std::format("repetitions : {}\n\n", reps);

  auto t0{std::chrono::steady_clock::now()};
  std::size_t sink{0};
  for (int i{0}; i < reps; ++i) {
    sink += first_char_by_value(text);  // copies the whole string every call
  }
  auto t1{std::chrono::steady_clock::now()};
  const auto by_value{
      std::chrono::duration_cast<std::chrono::microseconds>(t1 - t0)};

  t0 = std::chrono::steady_clock::now();
  sink = 0;
  for (int i{0}; i < reps; ++i) {
    sink += first_char_by_const_ref(text);  // no copy: bound, not copied
  }
  t1 = std::chrono::steady_clock::now();
  const auto by_const_ref{
      std::chrono::duration_cast<std::chrono::microseconds>(t1 - t0)};

  std::cout << std::format("pass by value     : {} us\n", by_value.count());
  std::cout << std::format("pass by const ref : {} us\n", by_const_ref.count());
  std::cout << std::format("total sink        : {}\n", sink);

  return 0;
}
