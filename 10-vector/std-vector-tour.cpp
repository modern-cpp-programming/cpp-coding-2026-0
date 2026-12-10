#include <iostream>
#include <vector>

void print(const std::vector<int>& values) {
  for (int value : values) {
    std::cout << value << ' ';
  }
  std::cout << '\n';
}

int main() {
  std::vector<int> values;
  values.push_back(10);
  values.push_back(20);
  values.push_back(30);

  std::cout << "size = " << values.size() << '\n';
  print(values);

  values.reserve(8);
  std::cout << "capacity >= 8: " << std::boolalpha << (values.capacity() >= 8) << '\n';
  std::cout << "size after reserve: " << values.size() << '\n';

  values[1] = 99;
  print(values);

  std::vector<int> copy{values};
  copy[0] = 7;
  std::cout << "values[0] = " << values[0] << ", copy[0] = " << copy[0] << '\n';

  std::vector<int> moved{std::move(copy)};
  std::cout << "copy.empty() = " << std::boolalpha << copy.empty() << '\n';
  std::cout << "moved.size() = " << moved.size() << '\n';

  std::cout << "distance = " << (values.end() - values.begin()) << '\n';
}
