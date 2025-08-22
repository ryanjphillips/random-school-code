#ifndef PUZZLE_H
#define PUZZLE_H

/*
DO NOT ALTER THIS FILE IN ANY WAY
*/

class Puzzle {

public: // variables made public for testing purposes
  int rows, cols;
  char **symbols;

  Puzzle() : rows(0), cols(0), symbols(nullptr) {}
  void create_grid(int rows, int cols);
  void fill_grid();
  void delete_grid();
  void print_grid();
  void shift_row(int row, bool reverse = false);
  void shift_col(int col, bool reverse = false);

}; // WARNING: This class is not memory-safe

#endif
