#include "puzzle.h"
#include <iostream>
using namespace std;

/*  FOR REFERENCE ONLY. DO NOT UNCOMMENT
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

};
*/

/*
Purpose: turn symbols into r-by-c dynamic char array
Tested by: unit_tests/unit_test_0
*/
void Puzzle::create_grid(int r, int c) {
  rows = r;
  cols = c;
  symbols = new char *[rows];
  for (int counter = 0; counter < rows; counter++) {
    symbols[counter] = new char[cols];
  }
}

/*
Purpose: Read in symbols to initialize puzzle
PROVIDED FOR YOU, no need to change
*/
void Puzzle::fill_grid() {
  for (int i = 0; i < rows; i++) {
    for (int j = 0; j < cols; j++) {
      cin >> symbols[i][j];
    }
  }
}

/*
Purpose: de-allocates symbols
Tested by: custom_test_memory_leaks
*/
void Puzzle::delete_grid() {
  for (int j = 0; j < rows; j++) {
    delete[] symbols[j];
    symbols[j] = nullptr;
  }

  delete[] symbols;
  symbols = nullptr;
}

/*
Purpose: Print contents of puzzle
PROVIDED FOR YOU, no need to change
*/
void Puzzle::print_grid() {
  for (int i = 0; i < rows; i++) {
    for (int j = 0; j < cols; j++)
      cout << symbols[i][j] << " ";
    cout << endl;
  }
  cout << endl;
}

/*
Purpose: shifts a row of symbols (right if reverse = false, left if reverse =
true), wrapping the furthest symbol around Tested by: unit_tests/unit_test_1-3
*/
void Puzzle::shift_row(int row, bool reverse) {

  if (reverse) {
    int buffer = symbols[row][0];
    int counter;
    for (counter = 0; counter < (cols - 1); counter++) {
      symbols[row][counter] = symbols[row][counter + 1];
    }

    symbols[row][counter] = buffer;

  } else {
    int buffer = symbols[row][cols - 1];
    int counter;
    for (counter = (cols - 1); counter > 0; counter--) {
      symbols[row][counter] = symbols[row][counter - 1];
    }

    symbols[row][0] = buffer;
  }
}

/*
Purpose: shifts a column of symbols (down if reverse = false, up if reverse =
true), wrapping the furthest symbol around Tested by: unit_tests/unit_test_4-6
*/
void Puzzle::shift_col(int col, bool reverse) {

  if (reverse) {
    int buffer = symbols[0][col];
    int counter;
    for (counter = 0; counter < (rows - 1); counter++) {
      symbols[counter][col] = symbols[counter + 1][col];
    }

    symbols[counter][col] = buffer;

  } else {
    int buffer = symbols[rows - 1][col];
    int counter;
    for (counter = (rows - 1); counter > 0; counter--) {
      symbols[counter][col] = symbols[counter - 1][col];
    }

    symbols[0][col] = buffer;
  }
}
