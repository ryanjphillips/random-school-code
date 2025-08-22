#ifndef COLLATZ_H
#define COLLATZ_H

/*
Take an integer as parameter and perform ONE STEP of the Collatz function
If the int is even, divide it by two
If the int is odd, multiply it by three and add one

https://en.wikipedia.org/wiki/Collatz_conjecture
*/
void Collatz(int &num) {
  /*
  THIS FUNCTION IS PASS-BY-VALUE
  FOR FULL POINTS, CHANGE IT TO PASS-BY-REFERENCE

  Write your code below to complete the function
  */

  if (num % 2 == 0) {
    num /= 2;
  } else {
    num = (num * 3) + 1;
  }
}

#endif
