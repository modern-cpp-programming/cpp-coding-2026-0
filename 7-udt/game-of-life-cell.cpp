// File: game-of-life-cell.cpp

#include <array>
#include <iostream>

constexpr int SIZE{6};

enum class Cell {
  dead = 0,
  alive = 1
};

// The board is padded with a border of dead cells (width 1),
// so counting the neighbors of an inner cell never goes out of bounds.
using Board =
    std::array<std::array<Cell, SIZE + 2>, SIZE + 2>;

int count_live_neighbors(const Board& board, int row, int col) {
  int count{};

  for (int dr{-1}; dr <= 1; ++dr) {
    for (int dc{-1}; dc <= 1; ++dc) {
      if ((dr != 0 || dc != 0) &&
          board[row + dr][col + dc] == Cell::alive) {
        ++count;
      }
    }
  }

  return count;
}

Cell next_cell_state(Cell current, int live_neighbors) {
  if (current == Cell::alive) {
    return (live_neighbors == 2 || live_neighbors == 3)
               ? Cell::alive
               : Cell::dead;
  }

  return live_neighbors == 3
             ? Cell::alive
             : Cell::dead;
}

Board next_generation(const Board& board) {
  Board next{};

  for (int row{1}; row <= SIZE; ++row) {
    for (int col{1}; col <= SIZE; ++col) {
      int neighbors{
          count_live_neighbors(board, row, col)};

      next[row][col] =
          next_cell_state(board[row][col], neighbors);
    }
  }

  return next;
}

void print_board(const Board& board) {
  for (int row{1}; row <= SIZE; ++row) {
    for (int col{1}; col <= SIZE; ++col) {
      std::cout
          << (board[row][col] == Cell::alive ? '*' : ' ')
          << ' ';
    }

    std::cout << '\n';
  }

  std::cout << '\n';
}

int main() {
  Board board{};

  // The initial pattern: two 2x2 blocks.
  board[2][2] = Cell::alive;
  board[2][3] = Cell::alive;
  board[3][2] = Cell::alive;
  board[3][3] = Cell::alive;

  board[4][4] = Cell::alive;
  board[4][5] = Cell::alive;
  board[5][4] = Cell::alive;
  board[5][5] = Cell::alive;

  print_board(board);

  for (int round{1}; round <= 10; ++round) {
    board = next_generation(board);

    std::cout << "Round " << round << ":\n";
    print_board(board);
  }
}
