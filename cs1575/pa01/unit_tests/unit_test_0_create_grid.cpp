#include "puzzle.h"
#include "test_utils.hpp"

int main(const int argc, const char **argv) {
  return test_wrapper(argc, argv, []() {
    int rows = 1000, cols = 1000;
    Puzzle p;

    try {
      p.create_grid(rows, cols);
      p.symbols[999][999] = 'x';
    }

    catch (...) {
      return false;
    }
    return true;
  });
}
