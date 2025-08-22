#include "puzzle.h"
#include <iostream>
using namespace std;

/* Start by implementing puzzle.cpp functions

Once unit_tests are passing,
Use puzzle functions here to pass stdio_tests */

bool isReverse(char streamCharacter) {
  if (streamCharacter == 'D' || streamCharacter == 'R') {
    return false;
  } else {
    return true;
  }
}

string isRowOrColumn(char streamCharacter) {
  if (streamCharacter == 'D' || streamCharacter == 'U') {
    return "column";
  } else {
    return "row";
  }
}

int main() {
  int puzzles = 0;
  int moves = 0;
  int index = 0;
  cin >> puzzles;
  Puzzle puzzle; // Use this puzzle object ONLY, don't create extras

  for (int k = 0; k < puzzles; k++) {

    cin >> puzzle.rows;
    cin >> puzzle.cols;
    cin >> moves;

    puzzle.create_grid(puzzle.rows, puzzle.cols);
    puzzle.fill_grid();
    char direction;

    for (int counter = 0; counter < moves; counter++) {

      cin >> index;
      cin >> direction;

      if (isRowOrColumn(direction) == "row") {
        puzzle.shift_row(index, isReverse(direction));

      } else {
        puzzle.shift_col(index, isReverse(direction));
      }
    }
    puzzle.print_grid();
    puzzle.delete_grid();
  }

  return 0;
}
