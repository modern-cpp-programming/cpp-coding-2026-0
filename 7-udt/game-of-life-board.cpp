// File: game-of-life-board.cpp

#include <array>
#include <iostream>
#include <stdexcept>

enum class Cell {
  dead = 0,
  alive = 1
};

struct Position {
  int row;
  int col;
};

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

class Board {
 public:
  static constexpr int size{6};

  Board() = default;

  Cell cell_at(Position position) const {
    check_position(position);
    return cells_[position.row][position.col];
  }

  void set_cell(Position position, Cell cell) {
    check_position(position);
    cells_[position.row][position.col] = cell;
  }

  Board next_generation() const {
    Board next{};

    for (int row{1}; row <= size; ++row) {
      for (int col{1}; col <= size; ++col) {
        Position position{row, col};

        int neighbors{
            count_live_neighbors(position)};

        next.cells_[row][col] =
            next_cell_state(
                cells_[row][col], neighbors);
      }
    }

    return next;
  }

 private:
  // The padding border of dead cells keeps neighbor counting in bounds.
  using Storage =
      std::array<std::array<Cell, size + 2>, size + 2>;

  Storage cells_{};

  static void check_position(Position position) {
    if (position.row < 1 || position.row > size ||
        position.col < 1 || position.col > size) {
      throw std::out_of_range{
          "board position out of range"};
    }
  }

  int count_live_neighbors(Position position) const {
    int count{};

    for (int dr{-1}; dr <= 1; ++dr) {
      for (int dc{-1}; dc <= 1; ++dc) {
        if ((dr != 0 || dc != 0) &&
            cells_[position.row + dr]
                  [position.col + dc] == Cell::alive) {
          ++count;
        }
      }
    }

    return count;
  }
};

void print_board(const Board& board) {
  for (int row{1}; row <= Board::size; ++row) {
    for (int col{1}; col <= Board::size; ++col) {
      Cell cell{
          board.cell_at({row, col})};

      std::cout
          << (cell == Cell::alive ? '*' : ' ')
          << ' ';
    }

    std::cout << '\n';
  }

  std::cout << '\n';
}

int main() {
  Board board{};

  // The initial pattern: two 2x2 blocks.
  constexpr std::array<Position, 8> initial_pattern{{
      {2, 2}, {2, 3}, {3, 2}, {3, 3},
      {4, 4}, {4, 5}, {5, 4}, {5, 5},
  }};

  for (Position position : initial_pattern) {
    board.set_cell(position, Cell::alive);
  }

  print_board(board);

  for (int round{1}; round <= 10; ++round) {
    board = board.next_generation();

    std::cout << "Round " << round << ":\n";
    print_board(board);
  }
}
