#ifndef VECTOR_H
#define VECTOR_H

#include <cassert>
#include <initializer_list>
#include <iostream>

template <typename T> class vector_iterator {
public:
  vector_iterator(T *data) : m_ptr{data} {}

  vector_iterator &operator=(vector_iterator iter) {
    m_ptr = iter.m_ptr;
    return *this;
  }
  T &operator*() const { return *m_ptr; }
  T *operator->() const { return m_ptr; }
  vector_iterator &operator++() {
    m_ptr++;
    return *this;
  }
  vector_iterator operator++(int) {
    vector_iterator tmp = *this;
    ++(*this);
    return tmp;
  }

  friend bool operator==(const vector_iterator<T> &src,
                         const vector_iterator<T> &other) {
    return src.m_ptr == other.m_ptr;
  }
  friend bool operator!=(const vector_iterator<T> &src,
                         const vector_iterator<T> &other) {
    return src.m_ptr != other.m_ptr;
  }
  template <typename T1>
  friend std::ostream &operator<<(std::ostream &out,
                                  const vector_iterator<T1> &iter) {
    return out << *(iter.m_ptr);
  }

  ~vector_iterator() { m_ptr = nullptr; }

private:
  T *m_ptr;
};

template <typename T> class vector {
public:
  explicit vector(std::size_t size) : m_size{size}, m_data{new T[size]} {}
  vector(const vector &v) : m_size{v.m_size}, m_data{new T[m_size]} {
    for (std::size_t i = 0; i < m_size; i++)
      m_data[i] = v.m_data[i];
  }
  vector(std::initializer_list<T> values)
      : m_size{static_cast<std::size_t>(values.size())}, m_data{new T[m_size]} {
    std::copy(std::begin(values), std::end(values), m_data);
  }
  vector(vector &&v) noexcept : m_size{v.m_size}, m_data{v.m_data} {
    v.m_data = nullptr;
    v.m_size = 0;
  }

  T at(std::size_t i) {
    assert(i >= 0 && i < m_size);
    return m_data[i];
  }
  T &operator[](std::size_t i) & {
    assert(i >= 0 && i < m_size);
    return m_data[i];
  }
  T &operator[](std::size_t i) const & {
    assert(i >= 0 && i < m_size);
    return m_data[i];
  }
  T operator[](std::size_t i) && = delete;
  vector &operator=(const vector &src) & {
    if (this == &src)
      return *this;
    assert(m_size == src.m_size);
    for (std::size_t i = 0; i < m_size; ++i)
      m_data[i] = src.m_data[i];
    return *this;
  }
  vector &operator=(std::initializer_list<T> values) {
    assert(m_size == values.size());
    std::copy(std::begin(values), std::end(values), m_data);
    return *this;
  }
  vector &operator=(vector &&src) noexcept {
    assert(m_size == src.m_size);
    delete[] m_data;
    m_data = src.m_data;
    src.m_data = nullptr;
    src.m_size = 0;
    return *this;
  }

  std::size_t size() const { return m_size; }

  vector_iterator<T> begin() { return vector_iterator(&m_data[0]); }

  vector_iterator<T> end() { return vector_iterator(&m_data[m_size]); }

  template <typename T1>
  friend T dot(const vector<T1> &v, const vector<T1> &w) {
    assert(v.m_size == w.m_size);
    T result = 0.0;

    for (std::size_t i = 0; i < v.m_size; i++) {
      result += v[i] * w[i];
    }

    return result;
  }
  template <typename T1>
  friend std::ostream &operator<<(std::ostream &out, const vector<T1> &v) {
    out << '[';

    for (std::size_t i = 0; i < v.m_size; i++) {
      out << v.m_data[i] << (i < v.m_size - 1 ? ", " : "");
    }

    return out << ']';
  }

  ~vector() { delete[] m_data; }

private:
  std::size_t m_size;
  T *m_data;
};
#endif // VECTOR_H
