// File: josephus-vector-bool.cpp
#include <format>
#include <iostream>
#include <vector>

int main() {
  int n{};
  std::cin >> n;

  // We assume that n >= 1.
  // soldiers[i] indicates whether soldier i + 1 is still alive.
  std::vector<bool> soldiers(n, true);

  int remaining{n};

  // Soldier 1, at index 0, is the first soldier to be skipped.
  int survivor{0};

  while (remaining > 1) {
    // Find the next living soldier after survivor.
    int victim{(survivor + 1) % n};
    while (!soldiers.at(victim)) {
      victim = (victim + 1) % n;
    }

    // Kill that victim.
    soldiers.at(victim) = false;
    --remaining;

    // The next living soldier becomes the one to be skipped.
    survivor = (victim + 1) % n;
    while (!soldiers.at(survivor)) {
      survivor = (survivor + 1) % n;
    }
  }

  std::cout << std::format("Last remaining soldier: {}\n", survivor + 1);

  return 0;
}
