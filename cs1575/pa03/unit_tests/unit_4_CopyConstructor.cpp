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

    for (int k = 0; k < 3; k++) {
      int r = rand() % 50;
      your_list.push_front(r);
    }

    MyList<int> your_copy = your_list;
    ListNode<int> *iter = your_list.begin();
    ListNode<int> *test_iter = your_copy.begin();
    while (iter->m_next != nullptr) {
      if (iter->m_data != test_iter->m_data)
        return false;
      iter = iter->m_next;
      test_iter = test_iter->m_next;
    }

    your_list.push_front(51);
    if (your_copy.begin()->m_data == 51) {
      cerr << "deep copy test failed" << endl;
      return false;
    }

    return true;
  });
}
