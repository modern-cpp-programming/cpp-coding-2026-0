// File: game-of-life.cpp
#include <array>
#include <chrono>
#include <cstdlib>
#include <iostream>
#include <thread>

constexpr int SIZE{6};

// The board is padded with a border of dead cells (width 1),
// so counting the neighbors of an inner cell never goes out of bounds.
using Board = std::array<std::array<int, SIZE + 2>, SIZE + 2>;

int main() {
  // The initial pattern: two 2x2 blocks.
  Board old_board{{
      {{0, 0, 0, 0, 0, 0, 0, 0}},
      {{0, 0, 0, 0, 0, 0, 0, 0}},
      {{0, 0, 1, 1, 0, 0, 0, 0}},
      {{0, 0, 1, 1, 0, 0, 0, 0}},
      {{0, 0, 0, 0, 1, 1, 0, 0}},
      {{0, 0, 0, 0, 1, 1, 0, 0}},
      {{0, 0, 0, 0, 0, 0, 0, 0}},
      {{0, 0, 0, 0, 0, 0, 0, 0}},
  }};

  // Print the initial board.
  for (int row{1}; row <= SIZE; ++row) {
    for (int col{1}; col <= SIZE; ++col) {
      std::cout << (old_board[row][col] ? '*' : ' ') << ' ';
    }
    std::cout << '\n';
  }
  std::cout << '\n';

  // Pause for 2 seconds so the initial board is visible.
  std::this_thread::sleep_for(std::chrono::seconds{2});

  Board next_board{};
  for (int round{1}; round <= 10; ++round) {
    // Clear the screen to show only the current generation.
#ifdef _WIN32
    // Use the command of the Windows console.
    std::system("cls");
#else
    // Use the command of the POSIX terminal.
    std::system("clear");
#endif

    // Compute the next generation from the old board.
    for (int row{1}; row <= SIZE; ++row) {
      for (int col{1}; col <= SIZE; ++col) {
        // Count the live neighbors of the current cell.
        int neighbors{
            old_board[row - 1][col - 1] + old_board[row - 1][col] +
            old_board[row - 1][col + 1] + old_board[row][col - 1] +
            old_board[row][col + 1] + old_board[row + 1][col - 1] +
            old_board[row + 1][col] + old_board[row + 1][col + 1]};

        // Apply the rules of the Game of Life.
        if (old_board[row][col]) {
          next_board[row][col] = (neighbors == 2 || neighbors == 3);
        } else {
          next_board[row][col] = (neighbors == 3);
        }
      }
    }

    // Print the new generation.
    std::cout << "Round " << round << ":\n";
    for (int row{1}; row <= SIZE; ++row) {
      for (int col{1}; col <= SIZE; ++col) {
        std::cout << (next_board[row][col] ? '*' : ' ') << ' ';
      }
      std::cout << '\n';
    }
    std::cout << '\n';

    // Pause for 2 seconds to make the evolution an animation.
    std::this_thread::sleep_for(std::chrono::seconds{2});

    // Copy the new generation back to the old board.
    for (int row{1}; row <= SIZE; ++row) {
      for (int col{1}; col <= SIZE; ++col) {
        old_board[row][col] = next_board[row][col];
      }
    }
  }
}
