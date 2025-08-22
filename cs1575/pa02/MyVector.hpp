/* Define all your MyVector-related functions here.
 * You do not need to include the h file.
 * It included this file at the bottom.
 */

// We're giving you these functions for free
// and as a guide for the syntax.

// Don't modify these freebies or risk breaking the tests!

using namespace std;

template <typename T> T &MyVector<T>::operator[](int i) {
  return data[i]; // no bounds checking!!
}

template <typename T> void MyVector<T>::push_back(const T &x) {
  if (m_size == m_capacity)
    reserve(m_capacity * 2); // double capacity if full

  data[m_size] = x;
  m_size++;
}

template <typename T> void MyVector<T>::pop_back() {
  if (m_size > 0)
    m_size--;
}

template <typename T> void MyVector<T>::reserve(int new_cap) {

  T *temp = new T[new_cap];
  for (int k = 0; k < m_size; k++)
    temp[k] = data[k];
  m_capacity = new_cap;
  delete[] data;
  data = temp;
}

// Another example: remember when writing an implementation in hpp,
// return type first, then scope just before the function name.
template <typename T> T &MyVector<T>::at(int index) {
  // Define the function here. Write this one yourself!
  if (index < 0 || index >= m_size) {
    throw out_of_range("Index out of range.");
  }

  return data[index];
}

/*
Also implement the following functions:
Please read MyVector.h carefully for details

/// Accessors & Modifiers ///
* int size()
* int capacity()
* T& front()
* T& back()

/// Default Member Functions ///
* ~MyVector()
* const MyVector<T>& operator=( const MyVector<T> &rhs )
* MyVector( const MyVector<T> &rhs )

/// Operations ///
* void insert(int i, const T& x)
* void erase(int i)
* bool find(const T& x)

/// Auxilliary ///
* void shrink_to_fit()
* void clear()
*/

template <typename T> void MyVector<T>::shrink_to_fit() {

  T *tmp = new T[m_size * 2];

  for (int counter = 0; counter < m_size; counter++) {
    tmp[counter] = data[counter];
  }

  m_capacity = m_size * 2;
  delete[] data;
  data = tmp;
}

template <typename T> int MyVector<T>::size() { return m_size; }

template <typename T> int MyVector<T>::capacity() { return m_capacity; }

template <typename T> T &MyVector<T>::front() { return at(0); }

template <typename T> T &MyVector<T>::back() { return at(m_size - 1); }

template <typename T> MyVector<T>::~MyVector() { delete[] data; }

template <typename T>
const MyVector<T> &MyVector<T>::operator=(const MyVector<T> &rhs) {
  if (this != &rhs) {
    T *tmp = new T[rhs.m_capacity];

    for (int k = 0; k < rhs.m_size; k++) { tmp[k] = rhs.data[k];
    }

    m_capacity = rhs.m_capacity;
    m_size = rhs.m_size;
    delete[] data;
    data = tmp;
  }

  return (*this);
}

template <typename T> MyVector<T>::MyVector(const MyVector<T> &rhs) {
  data = nullptr;
  *this = rhs;
}

template <typename T> void MyVector<T>::insert(int i, const T &x) {

  if (i < 0 || i > m_size) {
    throw out_of_range("Invalid index for insertion.");
  }

  if (m_size == m_capacity) {
    reserve(m_capacity * 2);
  }

  for (int counter = m_size; counter > i; counter--) {
    data[counter] = data[counter - 1];
  }

  data[i] = x;
  m_size++;
}

template <typename T> void MyVector<T>::erase(int i) {

  float forthSize = m_capacity * .25;

  if (m_size > 0) {

    for (int counter = i; counter < m_size - 1; counter++) {
      data[counter] = data[counter + 1];
    }

    if (m_size < forthSize) {
      shrink_to_fit();
    }
  }
  m_size--;
}

template <typename T> bool MyVector<T>::find(const T &x) {
  for (int counter = 0; counter < m_size; m_size++) {
    if (data[counter] == x) {
      return true;
    }
  }

  return false;
}

template <typename T> void MyVector<T>::clear() { m_size = 0; }
