#ifndef STACK_H
#define STACK_H

#include <algorithm>
#include <stdexcept>

class stack_overflow_exception : public std::runtime_error {
public:
  using std::runtime_error::runtime_error;
};

class stack_underflow_exception : public std::runtime_error {
public:
  using std::runtime_error::runtime_error;
};

template <typename T,
          std::size_t Capacity = std::max<std::size_t>(16, 1024 / sizeof(T))>
class stack {
public:
  stack() : m_data{new T[Capacity]}, m_size{0} {}
  ~stack() { delete[] m_data; }

  T top() { return m_data[m_size - 1]; }
  void pop() {
    if (empty())
      throw stack_underflow_exception("Stack is empty");
    m_size -= 1;
  }
  void push(T value) {
    if (full())
      throw stack_overflow_exception("Stack is full");
    m_size += 1;
    m_data[m_size - 1] = value;
  }
  void clear() { m_size = 0; }
  std::size_t size() { return m_size; }
  bool full() { return m_size == Capacity; }
  bool empty() { return m_size == 0; }

private:
  T *m_data;
  std::size_t m_size;
};
#endif // STACK_H
