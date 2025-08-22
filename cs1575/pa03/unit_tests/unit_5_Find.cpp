#include "MyList.h"
#include "test_utils.hpp"
#include <ctime>
#include <forward_list>
#include <stdlib.h>

int main(const int argc, const char **argv) {
  return test_wrapper(argc, argv, []() {
    time_t seed;
    srand(time(&seed));

    MyList<int> your_list;
    std::forward_list<int> test_list;

    your_list.push_front(rand() % 50);
    your_list.push_front(rand() % 50);
    your_list.push_front(rand() % 50);
    if (your_list.find(51) != nullptr)
      return false;

    your_list.push_front(51);
    your_list.push_front(rand() % 50);

    if (your_list.find(51) == nullptr)
      return false;

    return true;
  });
}
