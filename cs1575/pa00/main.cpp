#include "Collatz.h"
#include <iostream>
using namespace std;

// Work on Collatz.h first before proceeding
int main() {
  /*
  Write your code below to complete the assignment
  Check README.md for details
  Match formatting to the sample I/O provided
  Type command "./grade.sh" in the terminal to check your progress
  */

  string input;

  while (getline(cin, input)) {
    int numberOfLoops = 0;
    int numb = stoi(input);

    while (numb > 1) {

      Collatz(numb);
      numberOfLoops += 1;
    }

    cout << "Total stopping time of " << numberOfLoops << endl;
  }

  return 0;
}
