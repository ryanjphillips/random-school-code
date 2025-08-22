/* Sample main
 * Disclaimer: this file is not a unit test!

This is merely to work through compilation issues
or to provide a sandbox for testing functions
change it if you like, it is not graded

Background reading:

Vector
https://en.cppreference.com/w/cpp/container/forward_list
(This wiki the most “official”, but still unofficial, source of C++ knowledge
for end-programmers)

*/

#include "MyList.h"

int main() {
  MyList<int> l;

  l.push_front(4000);
  l.push_front(200);
  l.push_front(100);
  l.insert(l.begin(), 3);
  l.insert(l.begin()->m_next->m_next, 20);
  l.pop_front();

  MyList<int> t;

  t.push_front(4000);
  t.push_front(200);
  t.push_front(100);
  t.insert(t.begin(), 3);
  t.insert(t.begin()->m_next->m_next, 20);
  t.pop_front();

  t.splice_after(t.begin(), l);

  ListNode<int> *iter = t.begin();
  while (iter->m_next != nullptr) {
    cout << iter->m_data << endl;
    iter = iter->m_next;
  }

  return 0;
}
