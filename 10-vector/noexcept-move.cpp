#include <iostream>
#include <vector>

class LooseMove {
public:
  LooseMove() = default;
  LooseMove(const LooseMove&) {
    std::cout << "copy ";
  }
  LooseMove(LooseMove&&) noexcept(false) {
    std::cout << "move ";
  }
};

class TightMove {
public:
  TightMove() = default;
  TightMove(const TightMove&) {
    std::cout << "copy ";
  }
  TightMove(TightMove&&) noexcept {
    std::cout << "move ";
  }
};

int main() {
  std::cout << "LooseMove: ";
  std::vector<LooseMove> loose;
  loose.reserve(1);
  loose.emplace_back();
  loose.emplace_back();

  std::cout << "\nTightMove: ";
  std::vector<TightMove> tight;
  tight.reserve(1);
  tight.emplace_back();
  tight.emplace_back();

  std::cout << '\n';
}
