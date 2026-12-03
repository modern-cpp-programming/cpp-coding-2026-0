// File: josephus-vector-int.cpp
#include <cstddef>
#include <format>
#include <iostream>
#include <vector>

int main() {
  int n{};
  std::cin >> n;

  // We assume that n >= 1.
  // Store the numbers of the soldiers who are still alive.
  std::vector<int> soldiers;

  for (int number{1}; number <= n; number++) {
    soldiers.push_back(number);
  }

  // The first soldier to be killed is soldier 2, which is at index 1.
  std::size_t victim{1};

  while (soldiers.size() > 1) {
    soldiers.erase(soldiers.begin() + victim);

    // After the erasure, the soldier now at victim is skipped,
    // so the following soldier is killed next.
    // The remainder operation wraps the index around the circle.
    victim = (victim + 1) % soldiers.size();
  }

  std::cout << std::format("{} : {}\n", n, soldiers.front());

  return 0;
}
