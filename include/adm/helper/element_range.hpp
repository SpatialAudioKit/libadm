#pragma once

#include <algorithm>
#include <iterator>
#include <memory>
#include <vector>

namespace adm {

  namespace detail {

    /**
     * Minimal iterator range; provides begin(), end(), size() and forwards
     * to the underlying iterator pair.
     */
    template <typename Iterator>
    class IteratorRange {
     public:
      using iterator = Iterator;
      using const_iterator = Iterator;
      using value_type = typename std::iterator_traits<Iterator>::value_type;
      using reference = typename std::iterator_traits<Iterator>::reference;
      using difference_type =
          typename std::iterator_traits<Iterator>::difference_type;

      IteratorRange() = default;
      IteratorRange(Iterator first, Iterator last)
          : first_(std::move(first)), last_(std::move(last)) {}

      template <typename OtherIt,
                typename = std::enable_if_t<
                    std::is_constructible_v<Iterator, OtherIt>>>
      IteratorRange(OtherIt first, OtherIt last)
          : first_(Iterator(std::move(first))),
            last_(Iterator(std::move(last))) {}

      Iterator begin() const { return first_; }
      Iterator end() const { return last_; }

      bool empty() const { return first_ == last_; }
      difference_type size() const { return std::distance(first_, last_); }

     private:
      Iterator first_{};
      Iterator last_{};
    };

    template <typename Iterator>
    IteratorRange<Iterator> makeIteratorRange(Iterator first, Iterator last) {
      return IteratorRange<Iterator>{std::move(first), std::move(last)};
    }

    /**
     * Iterator adaptor that wraps a base iterator yielding
     * `std::shared_ptr<Element>` values, exposing
     * `std::shared_ptr<const Element>` instead.
     */
    template <typename Iterator, typename Element>
    class ConstSharedPtrIteratorAdaptor {
     public:
      using value_type = std::shared_ptr<const Element>;
      using reference = const std::shared_ptr<const Element>;
      using pointer = void;
      using difference_type =
          typename std::iterator_traits<Iterator>::difference_type;
      using iterator_category =
          typename std::iterator_traits<Iterator>::iterator_category;

      ConstSharedPtrIteratorAdaptor() = default;
      explicit ConstSharedPtrIteratorAdaptor(Iterator it) : it_(std::move(it)) {}

      reference operator*() const { return *it_; }

      ConstSharedPtrIteratorAdaptor& operator++() {
        ++it_;
        return *this;
      }
      ConstSharedPtrIteratorAdaptor operator++(int) {
        ConstSharedPtrIteratorAdaptor tmp(*this);
        ++it_;
        return tmp;
      }
      ConstSharedPtrIteratorAdaptor& operator--() {
        --it_;
        return *this;
      }
      ConstSharedPtrIteratorAdaptor operator--(int) {
        ConstSharedPtrIteratorAdaptor tmp(*this);
        --it_;
        return tmp;
      }
      ConstSharedPtrIteratorAdaptor& operator+=(difference_type n) {
        it_ += n;
        return *this;
      }
      ConstSharedPtrIteratorAdaptor& operator-=(difference_type n) {
        it_ -= n;
        return *this;
      }
      friend ConstSharedPtrIteratorAdaptor operator+(
          ConstSharedPtrIteratorAdaptor a, difference_type n) {
        a += n;
        return a;
      }
      friend ConstSharedPtrIteratorAdaptor operator+(
          difference_type n, ConstSharedPtrIteratorAdaptor a) {
        a += n;
        return a;
      }
      friend ConstSharedPtrIteratorAdaptor operator-(
          ConstSharedPtrIteratorAdaptor a, difference_type n) {
        a -= n;
        return a;
      }
      friend difference_type operator-(const ConstSharedPtrIteratorAdaptor& a,
                                       const ConstSharedPtrIteratorAdaptor& b) {
        return a.it_ - b.it_;
      }
      reference operator[](difference_type n) const { return *(it_ + n); }

      friend bool operator==(const ConstSharedPtrIteratorAdaptor& a,
                             const ConstSharedPtrIteratorAdaptor& b) {
        return a.it_ == b.it_;
      }
      friend bool operator!=(const ConstSharedPtrIteratorAdaptor& a,
                             const ConstSharedPtrIteratorAdaptor& b) {
        return a.it_ != b.it_;
      }
      friend bool operator<(const ConstSharedPtrIteratorAdaptor& a,
                            const ConstSharedPtrIteratorAdaptor& b) {
        return a.it_ < b.it_;
      }
      friend bool operator<=(const ConstSharedPtrIteratorAdaptor& a,
                             const ConstSharedPtrIteratorAdaptor& b) {
        return a.it_ <= b.it_;
      }
      friend bool operator>(const ConstSharedPtrIteratorAdaptor& a,
                            const ConstSharedPtrIteratorAdaptor& b) {
        return a.it_ > b.it_;
      }
      friend bool operator>=(const ConstSharedPtrIteratorAdaptor& a,
                             const ConstSharedPtrIteratorAdaptor& b) {
        return a.it_ >= b.it_;
      }

     private:
      Iterator it_{};
    };

    /**
     * Same as ConstSharedPtrIteratorAdaptor but for std::weak_ptr<Element>.
     */
    template <typename Iterator, typename Element>
    class ConstWeakPtrIteratorAdaptor {
     public:
      using value_type = std::weak_ptr<const Element>;
      using reference = const std::weak_ptr<const Element>;
      using pointer = void;
      using difference_type =
          typename std::iterator_traits<Iterator>::difference_type;
      using iterator_category =
          typename std::iterator_traits<Iterator>::iterator_category;

      ConstWeakPtrIteratorAdaptor() = default;
      explicit ConstWeakPtrIteratorAdaptor(Iterator it) : it_(std::move(it)) {}

      reference operator*() const {
        return std::weak_ptr<const Element>(*it_);
      }

      ConstWeakPtrIteratorAdaptor& operator++() {
        ++it_;
        return *this;
      }
      ConstWeakPtrIteratorAdaptor operator++(int) {
        ConstWeakPtrIteratorAdaptor tmp(*this);
        ++it_;
        return tmp;
      }
      ConstWeakPtrIteratorAdaptor& operator--() {
        --it_;
        return *this;
      }
      ConstWeakPtrIteratorAdaptor operator--(int) {
        ConstWeakPtrIteratorAdaptor tmp(*this);
        --it_;
        return tmp;
      }
      ConstWeakPtrIteratorAdaptor& operator+=(difference_type n) {
        it_ += n;
        return *this;
      }
      ConstWeakPtrIteratorAdaptor& operator-=(difference_type n) {
        it_ -= n;
        return *this;
      }
      friend ConstWeakPtrIteratorAdaptor operator+(
          ConstWeakPtrIteratorAdaptor a, difference_type n) {
        a += n;
        return a;
      }
      friend ConstWeakPtrIteratorAdaptor operator+(
          difference_type n, ConstWeakPtrIteratorAdaptor a) {
        a += n;
        return a;
      }
      friend ConstWeakPtrIteratorAdaptor operator-(
          ConstWeakPtrIteratorAdaptor a, difference_type n) {
        a -= n;
        return a;
      }
      friend difference_type operator-(const ConstWeakPtrIteratorAdaptor& a,
                                       const ConstWeakPtrIteratorAdaptor& b) {
        return a.it_ - b.it_;
      }

      friend bool operator==(const ConstWeakPtrIteratorAdaptor& a,
                             const ConstWeakPtrIteratorAdaptor& b) {
        return a.it_ == b.it_;
      }
      friend bool operator!=(const ConstWeakPtrIteratorAdaptor& a,
                             const ConstWeakPtrIteratorAdaptor& b) {
        return a.it_ != b.it_;
      }

     private:
      Iterator it_{};
    };

    /**
     * Helper template to get the iterator_range type for
     * `std::shared_ptr<Element>` in an `std::vector`.
     */
    template <typename Element>
    struct ElementRangeImpl {
      using type = IteratorRange<
          typename std::vector<std::shared_ptr<Element>>::const_iterator>;
    };

    /**
     * Specialization for `const Element` that exposes
     * `std::shared_ptr<const Element>` values via the adaptor.
     */
    template <typename Element>
    struct ElementRangeImpl<const Element> {
      using type = IteratorRange<ConstSharedPtrIteratorAdaptor<
          typename std::vector<std::shared_ptr<Element>>::const_iterator,
          Element>>;
    };

    template <typename Element>
    struct ElementRangeWeakImpl {
      using type = IteratorRange<
          typename std::vector<std::weak_ptr<Element>>::const_iterator>;
    };

    template <typename Element>
    struct ElementRangeWeakImpl<const Element> {
      using type = IteratorRange<ConstWeakPtrIteratorAdaptor<
          typename std::vector<std::weak_ptr<Element>>::const_iterator,
          Element>>;
    };

  }  // namespace detail

  /**
   * @brief Proxy access to a STL iterator range of Adm elements
   *
   * Templated alias yielding a range of `std::shared_ptr<>` (or
   * `std::shared_ptr<const T>` when instantiated with `const T`) to ADM
   * elements.
   */
  template <typename Element>
  using ElementRange = typename detail::ElementRangeImpl<Element>::type;

  template <typename Element>
  using ElementWeakRange = typename detail::ElementRangeWeakImpl<Element>::type;

  namespace detail {

    template <typename Element, typename Container>
    ElementRange<const Element> makeElementRange(const Container &container) {
      using const_iterator = typename Container::const_iterator;
      using Adaptor = ConstSharedPtrIteratorAdaptor<const_iterator, Element>;
      return makeIteratorRange(Adaptor(container.cbegin()),
                               Adaptor(container.cend()));
    }

    template <typename Element, typename Container>
    ElementRange<Element> makeElementRange(Container &container) {
      return makeIteratorRange(container.cbegin(), container.cend());
    }

    template <typename Element, typename Container>
    std::vector<std::shared_ptr<Element>> lockWeakRange(const Container &c) {
      std::vector<std::shared_ptr<Element>> result;
      std::transform(c.cbegin(), c.cend(), std::back_inserter(result),
                     [](std::weak_ptr<Element> w) { return w.lock(); });
      return result;
    }

  }  // namespace detail

}  // namespace adm
