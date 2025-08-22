/* Sample main
 * Disclaimer: this file is not a unit test!

This is merely to work through compilation issues
or to provide a sandbox for testing functions
change it if you like, it is not graded

Background reading:

General container library
http://en.cppreference.com/w/cpp/container

Vector
http://en.cppreference.com/w/cpp/container/vector
(This wiki the most “official”, but still unofficial, source of C++ knowledge
for end-programmers)

http://www.cplusplus.com/reference/vector/vector/
(This may also help, but if these links differ, go with en.cppreference.com
instead)

Overloading operator syntax
https://en.wikipedia.org/wiki/Operators_in_C_and_C%2B%2B
*/

// USE THIS TO TEST, BUT REMOVE LATER
#include <vector>

/// Uncomment this:
#include "MyVector.h"

int main() {
  MyVector<int> v;

  cout << v.size() << endl;
  v.push_back(4000);
  cout << v.at(0) << endl;
  cout << v.capacity() << endl;
  v.reserve(10);
  cout << v.capacity() << endl;
  v.push_back(200);
  v.push_back(100);
  v.insert(0, 3);
  v.insert(v.size(), 20);

  for (int i = 0; i < v.size(); i++) {
    cout << v.at(i) << endl;
    cout << v[i] << endl;
  }

  MyVector<int> v2 = v;

  v.clear();
  v.push_back(0);
  v2.pop_back();
  v.shrink_to_fit();

  //
  for (int j = 0; j < 5; j++) {
    int ri = rand() % v2.size();
    v2.erase(ri);
  }
  //

  MyVector<int> v3;
  v3 = v2;

  v.push_back(7);
  v2.push_back(7);
  v3.push_back(7);

  return 0;
}
