#ifndef RATIONAL_H
#define RATIONAL_H

#include <compare>
#include <ostream>

struct zero_denominator {};

template <typename T> class rational {
public:
  rational(T a, T b);
  rational(T a);

  bool operator==(const rational &r2) const;

  std::weak_ordering operator<=>(const rational &r2) const;

  rational operator+(rational right);
  rational operator-(rational right);
  rational operator*(rational right);
  rational operator/(rational right);

  void operator+=(rational right);
  void operator-=(rational right);
  void operator*=(rational right);
  void operator/=(rational right);

  T get_value();
  T denominator();

  friend std::ostream &operator<<(std::ostream &os, const rational &r);

private:
  void normalize(T a, T b);

  static_assert(sizeof(long long) > sizeof(unsigned),
                "Correct comparison not guaranteed.");
  static long long ll(unsigned x) { return static_cast<long long>(x); }

  T p;
  T q;
};

template <typename T> rational<T>::rational(T a, T b) { normalize(a, b); }

template <typename T> rational<T>::rational(T a) : p{a}, q{1} {}

template <typename T> bool rational<T>::operator==(const rational &r2) const {
  return p * ll(r2.q) == r2.p * ll(q);
}

template <typename T>
std::weak_ordering rational<T>::operator<=>(const rational &r2) const {
  return p * ll(r2.q) <=> r2.p * ll(q);
}

template <typename T> rational<T> rational<T>::operator+(rational right) {
  return rational(p * right.q + right.p * q, q * right.q);
}

template <typename T> rational<T> rational<T>::operator-(rational right) {
  return rational(p * right.q - right.p * q, q * right.q);
}

template <typename T> rational<T> rational<T>::operator*(rational right) {
  return rational(p * right.p, q * right.q);
}

template <typename T> rational<T> rational<T>::operator/(rational right) {
  return rational(p * right.q, q * right.p);
}

template <typename T> void rational<T>::operator+=(rational right) {
  int a = p * right.q + right.p * q, b = q * right.q;
  normalize(a, b);
}

template <typename T> void rational<T>::operator-=(rational right) {
  int a = p * right.q - right.p * q, b = q * right.q;
  normalize(a, b);
}

template <typename T> void rational<T>::operator*=(rational right) {
  int a = p * right.p, b = q * right.q;
  normalize(a, b);
}

template <typename T> void rational<T>::operator/=(rational right) {
  int a = p * right.q, b = q * right.p;
  normalize(a, b);
}

template <typename T> T rational<T>::get_value() {
  return static_cast<double>(p) / static_cast<double>(q);
}

template <typename T> T rational<T>::denominator() { return q; }

template <typename T>
std::ostream &operator<<(std::ostream &os, const rational<T> &r) {
  os << r.p << "/" << r.q;

  return os;
}

/* @brief: Compute the greatest common denominator of a and b using Euclid's
 * algorithm.
 * @param: `int` a is a positive integer.
 * @param: `int` b is a positive integer.
 */
template <typename T> T euclid(T a, T b) {
  if (b == 0)
    return a;
  return euclid(b, a % b);
}

template <typename T> void rational<T>::normalize(T a, T b) {
  if (b == 0)
    throw zero_denominator{};

  if (a == 0) {
    a = 0;
    b = 1;
    return;
  }

  auto gcd = euclid(abs(a), abs(b));
  p = (a / gcd) * (b < 0 ? -1 : 1);
  q = abs(b) / gcd;
}
#endif // RATIONAL_H
