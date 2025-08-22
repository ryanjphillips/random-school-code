#include "Collatz.h"
#include "test_utils.hpp"

int main(const int argc, const char **argv) {
  return test_wrapper(argc, argv, []() {
    int num = 4;
    Collatz(num); // Checking for pass-by-reference
    return (num == 2);
  });
}
