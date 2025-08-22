/* Here in the .cpp you should define and implement everything declared in the
 * .h file.
 */

#include "maze.h"

void fill_matrix(string *matrix, int rows) {
  for (int j = 0; j < rows; j++) {
    getline(cin, matrix[j]);
  }
}

void print_matrix(const string *matrix, int rows) {
  for (int j = 0; j < rows; j++) {
    cout << matrix[j] << "\n";
  }
}

string *build_matrix(int rows) {
  string *mazeArray = new string[rows];
  return mazeArray;
}

void delete_matrix(string *&matrix) { delete[] matrix; }

void find_start(string *matrix, int rows, int &row, int &col) {
  // rows is given in the input
  // row is the location and the length of the matrix
  // col is the location
  for (int outerCounter = 0; outerCounter < rows; outerCounter++) {
    for (int innerCounter = 0;
         innerCounter < static_cast<int>(matrix[outerCounter].length());
         innerCounter++) {
      char compareChar = matrix[outerCounter][innerCounter];
      if (compareChar == 'S') {
        row = outerCounter;
        col = innerCounter;
        return;
      }
    }
  }
}

bool at_end(string *matrix, int row, int col) {

  char compareChar = matrix[row][col];
  if (compareChar == 'E') {
    return true;
  }
  return false;
}

bool valid_move(string *matrix, int row, int col, const string &direction) {
  if (direction == "NORTH") {
    row--;
  } else if (direction == "SOUTH") {
    row++;
  } else if (direction == "EAST") {
    col++;
  } else {
    col--;
  }

  char matrixChar = matrix[row][col];
  return (matrixChar == ' ' || matrixChar == 'E');
}

bool find_exit(string *matrix, int row, int col) {

  const string directionQueue[4] = {"NORTH", "EAST", "SOUTH", "WEST"};

  // Base Case #1: The E is found. There is a solution.
  if (at_end(matrix, row, col)) {
    return true;
  }

  for (int counter = 0; counter < 4; counter++) {

    string direction = directionQueue[counter];

    // Recursive Case: Going down each path. Each maze is a branch.
    if (valid_move(matrix, row, col, direction)) {

      int newRow = row;
      int newCol = col;

      if (direction == "NORTH") {
        newRow--;
      } else if (direction == "SOUTH") {
        newRow++;
      } else if (direction == "EAST") {
        newCol++;
      } else if (direction == "WEST") {
        newCol--;
      }

      if (matrix[newRow][newCol] != 'E') {
        matrix[newRow][newCol] = '@';
      }

      // If find_exit ever equals true it will cascade up.
      if (find_exit(matrix, newRow, newCol)) {
        return true;
      }
      matrix[newRow][newCol] = ' ';
    }
  }

  return false;
}
