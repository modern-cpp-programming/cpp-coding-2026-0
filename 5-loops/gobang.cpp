// File: gobang.cpp
#include <array>
#include <iostream>

constexpr int ROW{15};
constexpr int COL{15};

constexpr int BLANK{0};
constexpr int BLACK{1};
constexpr int WHITE{-1};

using Board = std::array<std::array<int, COL>, ROW>;

int main() {
  // chess[i][j] is the state of the cell at row i and column j.
  Board chess{};

  int loc_i{-1};
  int loc_j{-1};
  int player{WHITE};
  int winner{BLANK};

  do {
    // Step 1. Print the whole chess board.
    std::cout << "   ";
    for (int j{0}; j < COL; ++j) {
      std::cout << j << "  ";
    }
    std::cout << '\n';

    for (int i{0}; i < ROW; ++i) {
      std::cout << i << "  ";
      for (int j{0}; j < COL; ++j) {
        if (chess[i][j] == BLANK) {
          std::cout << "|__";
        } else if (chess[i][j] == BLACK) {
          std::cout << "| *";
        } else {  // chess[i][j] == WHITE
          std::cout << "| O";
        }
      }
      std::cout << '\n';
    }

    // Step 2. Judge whether the last move wins the game.
    for (int i{0}; i < ROW; ++i) {
      for (int j{0}; j < COL; ++j) {
        if (chess[i][j] == BLANK) {
          continue;
        }

        // Horizontal: five consecutive cells to the right.
        if (j <= COL - 5 && chess[i][j] == chess[i][j + 1] &&
            chess[i][j] == chess[i][j + 2] &&
            chess[i][j] == chess[i][j + 3] &&
            chess[i][j] == chess[i][j + 4]) {
          winner = -player;
          goto game_over;
        }

        // Vertical: five consecutive cells downwards.
        if (i <= ROW - 5 && chess[i][j] == chess[i + 1][j] &&
            chess[i][j] == chess[i + 2][j] &&
            chess[i][j] == chess[i + 3][j] &&
            chess[i][j] == chess[i + 4][j]) {
          winner = -player;
          goto game_over;
        }

        // Diagonal down-left.
        if (i <= ROW - 5 && j >= 4 && chess[i][j] == chess[i + 1][j - 1] &&
            chess[i][j] == chess[i + 2][j - 2] &&
            chess[i][j] == chess[i + 3][j - 3] &&
            chess[i][j] == chess[i + 4][j - 4]) {
          winner = -player;
          goto game_over;
        }

        // Diagonal down-right.
        if (i <= ROW - 5 && j <= COL - 5 && chess[i][j] == chess[i + 1][j + 1] &&
            chess[i][j] == chess[i + 2][j + 2] &&
            chess[i][j] == chess[i + 3][j + 3] &&
            chess[i][j] == chess[i + 4][j + 4]) {
          // The last move is made by the player before switching,
          // so the winner is the previous player.
          winner = -player;
          goto game_over;
        }
      }
    }

    // Step 3. Let the current player play and switch the player.
    std::cout << "Player " << (player == WHITE ? "WHITE (O)" : "BLACK (*)")
              << "! Please enter the location: ";
    std::cin >> loc_i >> loc_j;

    // The input (-1, -1) ends the game.
    if (loc_i == -1 && loc_j == -1) {
      break;
    }

    while (loc_i < 0 || loc_i >= ROW || loc_j < 0 || loc_j >= COL ||
           chess[loc_i][loc_j] != BLANK) {
      std::cout << "The location is invalid. Please enter again: ";
      std::cin >> loc_i >> loc_j;
    }

    chess[loc_i][loc_j] = (player == WHITE ? WHITE : BLACK);
    player = (player == WHITE ? BLACK : WHITE);
  } while (true);

game_over:
  if (winner != BLANK) {
    std::cout << "Player " << (winner == WHITE ? "WHITE (O)" : "BLACK (*)")
              << " wins!\n";
  }
}
