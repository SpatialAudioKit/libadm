#pragma once
#include <ostream>
#include <type_traits>
#include <variant>

namespace adm {

  namespace detail {
    template <typename T>
    struct is_std_variant : std::false_type {};
    template <typename... Ts>
    struct is_std_variant<std::variant<Ts...>> : std::true_type {};
  }  // namespace detail

  template <class Element>
  auto operator<<(std::ostream& os,
                  const Element& element) -> decltype(element.print(os), os) {
    element.print(os);
    return os;
  }

  template <class Variant,
            typename = std::enable_if_t<detail::is_std_variant<Variant>::value>>
  std::ostream& operator<<(std::ostream& os, const Variant& v) {
    std::visit([&os](const auto& alternative) { os << alternative; }, v);
    return os;
  }

}  // namespace adm
