#pragma once
#include <vector>

template <typename T>
struct Expect {
  T value;
  bool ok;
  bool neg;

  explicit Expect(const T& v) : value(v), ok(true), neg(false) {}

  operator bool() const { return ok; }

  Expect& Not() {
    neg = !neg;
    return *this;
  }

  Expect& toBe(const T& y) {
    return apply(value == y);
  }

  Expect& toBeOneOf(const std::vector<T>& vec) {
    bool found = false;
    for (const auto& e : vec) {
      if (value == e) { found = true; break; }
    }
    return apply(found);
  }

  Expect& le(const T& y) {
    // x <= y  <=>  !(y < x)
    return apply(!(y < value));
  }

  Expect& ge(const T& y) {
    // x >= y  <=>  !(value < y)
    return apply(!(value < y));
  }

  Expect& lt(const T& y) {
    return apply(value < y);
  }

  Expect& gt(const T& y) {
    // x > y  <=>  y < x
    return apply(y < value);
  }

private:
  Expect& apply(bool cond) {
    if (neg) cond = !cond;
    ok = ok && cond;
    return *this;
  }
};

template <typename T>
Expect<T> expect(const T& v) {
  return Expect<T>(v);
}
