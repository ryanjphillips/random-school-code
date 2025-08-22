/* Clean and simple version of the doubly linked std::list
 * This is your h file. Do not edit it!
 * If you want to know what the functions do,
 * Read the links in the assignment description from en.cppreference.
 * Make sure to test your list with multiple types: (e.g., int, char, long,
 * etc.) Check both books to see which one has a similar implementation you can
 * use as your guide!
 */

#ifndef MYLIST_H
#define MYLIST_H

#include <iostream>
using std::cerr;
using std::cin;
using std::cout;
using std::endl;
using std::string;

template <typename T> class ListNode {
public:
  T m_data;

  ListNode<T> *m_next;
};

template <typename T> class MyList {
private:
  ListNode<T> *m_head = nullptr;

  int m_size;

public:
  ListNode<T> *begin(); // For mimicking stdlib iterators

  MyList();

  ~MyList();

  MyList<T> &operator=(const MyList<T> &rhs);

  MyList(const MyList<T> &rhs);

  T &front();

  int size();

  // Turn list into 'count' copies of 'value'
  // Any existing data should be safely removed if necessary
  void assign(int count, const T &value);

  // Default list size of 0, with one sentinel node
  void clear();

  void push_front(const T &value);

  void pop_front();

  // Insert 'value' to the position pointed to by 'iter'
  // The element pointed to by 'iter' should come after 'value' when finished
  void insert(ListNode<T> *iter, const T &value);

  // Removes all elements in list that are equal to value.
  // You do NOT need a special case for 0-big lists (i.e., no if size == 0).
  void remove(T value);

  // Removes element at position pointed to by 'iter'
  void erase(ListNode<T> *iter);

  // If 'value' is in the list, return pointer to first node containing 'value'
  // If 'value' is not in the list, return nullptr
  ListNode<T> *find(const T &value);

  // Reverse the order of elements in the list
  // COMMON INTERVIEW CHALLENGE
  // Can be done with clever manipulation of pointers, no new/delete needed!
  void reverse();

  // READ CAREFULLY
  // Moves data elements from 'source' into list
  // 'source' should be empty list afterwards
  // Data from 'source should go after the position pointed to by 'splice_point'
  // Ex:
  // list - [1, 2, 3(splice_point), 4], source - [5, 6]
  // list.splice_after(splice_point, source)
  // list - [1, 2, 3, 5, 6, 4], source - []
  // Can be done with precision pointer surgery, no new/delete needed!
  void splice_after(ListNode<T> *splice_point, MyList &source);
};

#include "MyList.hpp"

#endif
