// File: matrix-saddle.cpp
#include <array>
#include <iostream>

constexpr int M{5};
constexpr int N{5};

using Matrix = std::array<std::array<int, N>, M>;
using FlagMatrix = std::array<std::array<bool, N>, M>;

int main() {
  Matrix a{{
    {3, 7, 3, 9, 3},
    {3, 6, 3, 6, 3},
    {4, 5, 4, 5, 4},
    {3, 6, 3, 6, 3},
    {3, 8, 3, 8, 3},
  }};

  // max_in_row[i][j] indicates whether a[i][j] is the maximum of row i.
  FlagMatrix max_in_row{};
  // min_in_col[i][j] indicates whether a[i][j] is the minimum of column j.
  FlagMatrix min_in_col{};

  // Mark all maximum points in each row.
  for (int i{0}; i < M; ++i) {
    int max{a[i][0]};
    for (int j{1}; j < N; ++j) {
      if (a[i][j] > max) {
        max = a[i][j];
      }
    }

    for (int j{0}; j < N; ++j) {
      if (a[i][j] == max) {
        max_in_row[i][j] = true;
      }
    }
  }

  // Mark all minimum points in each column.
  for (int j{0}; j < N; ++j) {
    int min{a[0][j]};
    for (int i{1}; i < M; ++i) {
      if (a[i][j] < min) {
        min = a[i][j];
      }
    }

    for (int i{0}; i < M; ++i) {
      if (a[i][j] == min) {
        min_in_col[i][j] = true;
      }
    }
  }

  // Print the matrix, with saddle points enclosed in brackets.
  for (int i{0}; i < M; ++i) {
    for (int j{0}; j < N; ++j) {
      if (max_in_row[i][j] && min_in_col[i][j]) {
        std::cout << '[' << a[i][j] << ']';
      } else {
        std::cout << ' ' << a[i][j] << ' ';
      }
    }
    std::cout << '\n';
  }
}
