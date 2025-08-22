/*
 * Implementation file for a clean and simple linked list
 * std::forward_list syntax
 */

// These are freebies, touch at your own risk
// Tests may depend on these working!
template <typename T> ListNode<T> *MyList<T>::begin() { return m_head; }

template <typename T> MyList<T>::MyList() {
  m_size = 0;
  m_head = new ListNode<T>;
  m_head->m_next = nullptr;
}

template <typename T> int MyList<T>::size() { return m_size; }

template <typename T> T &MyList<T>::front() { return m_head->m_data; }

template <typename T> void MyList<T>::push_front(const T &value) {
  ListNode<T> *tmp = new ListNode<T>;
  tmp->m_data = value;
  tmp->m_next = m_head;
  m_head = tmp;
  m_size++;
}

template <typename T> void MyList<T>::pop_front() {
  ListNode<T> *tmp = m_head->m_next;
  delete m_head;
  m_head = tmp;
  m_size--;
}

// Implement each of the functions below
// PLEASE READ MyList.h carefully for details on each!
// Check out unit_tests/ and mem_tests/ for grading details

template <typename T> MyList<T>::~MyList() {
  clear();
  delete m_head;
}

template <typename T> MyList<T> &MyList<T>::operator=(const MyList<T> &rhs) {
  ListNode<T> *p = m_head;
  ListNode<T> *q = rhs.m_head;

  while (q->m_next != nullptr) {
    insert(p, q->m_data);
    p = p->m_next;
    q = q->m_next;
  }

  m_size = rhs.m_size;
  return *this;
}

template <typename T> MyList<T>::MyList(const MyList<T> &rhs) {

  m_head = new ListNode<T>;
  m_head->m_next = nullptr;

  *this = rhs;
}

template <typename T> void MyList<T>::assign(int count, const T &value) {

  clear();
  ListNode<T> *previousNode = m_head;

  for (int counter = 0; counter < count; counter++) {
    ListNode<T> *newNode = new ListNode<T>;
    newNode->m_data = value;
    newNode->m_next = previousNode;
    previousNode = newNode;
    m_size++;
  }
  m_head = previousNode;
}

template <typename T> void MyList<T>::clear() {

  ListNode<T> *tmp;
  tmp = m_head->m_next;
  while (tmp != nullptr) {
    delete m_head;
    m_head = tmp;
    tmp = m_head->m_next;
  }

  m_size = 0;
}

template <typename T>
void MyList<T>::insert(ListNode<T> *iter, const T &value) {

  ListNode<T> *tmp = new ListNode<T>;
  tmp->m_data = iter->m_data;
  tmp->m_next = iter->m_next;
  iter->m_data = value;
  iter->m_next = tmp;
  m_size++;
}

template <typename T> void MyList<T>::erase(ListNode<T> *iter) {
  ListNode<T> *tmp = iter->m_next;
  iter->m_data = tmp->m_data;
  iter->m_next = tmp->m_next;
  delete tmp;
  m_size--;
}

template <typename T> void MyList<T>::reverse() {
  ListNode<T> *previousNode = nullptr;
  ListNode<T> *currentNode = m_head;
  ListNode<T> *temp = nullptr;

  // To reverse a linked list you need to "flip" the m_next to the previous
  // node.
  while (currentNode->m_next != nullptr) {
    temp = currentNode->m_next;

    // Setting the current node to the previous node
    currentNode->m_next = previousNode;

    // Moving to the next node.
    previousNode = currentNode;
    currentNode = temp;
  }

  m_head->m_next = previousNode;
}

template <typename T> ListNode<T> *MyList<T>::find(const T &value) {
  ListNode<T> *tmp = m_head;
  while (tmp->m_next != nullptr) {
    if (tmp->m_data == value) {
      return tmp;
    }

    tmp = tmp->m_next;
  }

  return nullptr;
}

template <typename T>
void MyList<T>::splice_after(ListNode<T> *splice_point, MyList<T> &source) {

  // Check to make sure that slice_point isn't a null pointer

  if (splice_point->m_next != nullptr && splice_point != NULL) {

    ListNode<T> *temp = splice_point->m_next;

    // make variable that reference to the last node after the loop.
    ListNode<T> *lastNode = source.m_head;

    // Gets the last item in the list. AND delete the sentinel node
    while (lastNode->m_next->m_next != nullptr) {

      lastNode = lastNode->m_next;
      // cout << lastNode->m_data << endl;
    }

    // Reference to sentinel node (we need to take it to the source head)
    ListNode<T> *sent = lastNode->m_next;

    // Reconnect splice point with modified source.
    // Reconnect right side of splice_point to the source.
    splice_point->m_next = source.m_head;
    lastNode->m_next = temp;

    // Clean up and set sizes
    m_size += source.m_size;
    source.m_head = sent;
    source.m_size = 0;
  }
}
