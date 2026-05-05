#pragma once
#include <cstdint>
#include <numeric>
#include <stdexcept>
#include "../elements/time.hpp"

namespace adm {

  /// Reduced rational number used by the time conversion utilities.
  ///
  /// On construction, numerator and denominator are reduced by their greatest
  /// common divisor, and the sign is normalised so that the denominator is
  /// always positive.
  template <typename T>
  class Rational {
   public:
    Rational() : num_(0), den_(1) {}

    Rational(T numerator, T denominator) : num_(numerator), den_(denominator) {
      if (den_ == 0) throw std::invalid_argument("zero denominator");
      normalise();
    }

    T numerator() const { return num_; }
    T denominator() const { return den_; }

    friend bool operator==(const Rational& a, const Rational& b) {
      return a.num_ == b.num_ && a.den_ == b.den_;
    }
    friend bool operator!=(const Rational& a, const Rational& b) {
      return !(a == b);
    }

    friend Rational operator+(const Rational& a, const Rational& b) {
      return Rational(a.num_ * b.den_ + b.num_ * a.den_, a.den_ * b.den_);
    }
    friend Rational operator-(const Rational& a, const Rational& b) {
      return Rational(a.num_ * b.den_ - b.num_ * a.den_, a.den_ * b.den_);
    }
    friend Rational operator*(const Rational& a, const Rational& b) {
      return Rational(a.num_ * b.num_, a.den_ * b.den_);
    }
    friend Rational operator/(const Rational& a, const Rational& b) {
      return Rational(a.num_ * b.den_, a.den_ * b.num_);
    }

   private:
    void normalise() {
      if (den_ < 0) {
        num_ = -num_;
        den_ = -den_;
      }
      T g = std::gcd(num_ < 0 ? -num_ : num_, den_);
      if (g > 1) {
        num_ /= g;
        den_ /= g;
      }
    }

    T num_;
    T den_;
  };

  using RationalTime = Rational<int64_t>;

  inline RationalTime asRational(const FractionalTime &t) {
    return {t.numerator(), t.denominator()};
  }

  inline RationalTime asRational(const Time &t) {
    FractionalTime fractional = t.asFractional();
    return {fractional.numerator(), fractional.denominator()};
  }

  inline FractionalTime asFractionalTime(const RationalTime &t) {
    return {t.numerator(), t.denominator()};
  }

  inline Time asTime(const RationalTime &t) { return asFractionalTime(t); }
}  // namespace adm
