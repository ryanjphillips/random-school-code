#include "puzzle.h"
#include "test_utils.hpp"

int main(const int argc, const char **argv) {
  return test_wrapper(argc, argv, []() {
    int rows = 3, cols = 3;
    Puzzle p;
    p.create_grid(rows, cols);
    char **test_grid = new char *[rows];
    for (int k = 0; k < cols; k++)
      test_grid[k] = new char[cols];
    char sym;
    for (int i = 0; i < rows; i++)
      for (int j = 0; j < cols; j++) {
        sym = 5 * (j + 1) + i;
        test_grid[i][j] = sym;
        p.symbols[i][j] = sym;
      }
    // reverse shift
    p.shift_col(2, true);
    if (p.symbols[0][2] != test_grid[1][2] ||
        p.symbols[1][2] != test_grid[2][2] ||
        p.symbols[2][2] != test_grid[0][2])
      return false;

    return true;
  });
}
