#ifndef _TUPLE_HPP_
#define _TUPLE_HPP_

#include <functional>
#include <tuple>

template <typename... a> class tuple : public std::tuple<a...> {
private:
  using parent = typename std::tuple<a...>;

public:
  tuple(const std::tuple<a...> &tpl) : parent(tpl) {}
  tuple(const a &...values) : parent(values...) {}
};

template <typename... a> class flatten {};

template <> class flatten<> {
public:
  using type = tuple<>;
};
template <typename a, typename... b> class flatten<a, tuple<b...>> {
public:
  using type = tuple<a, b...>;

  static const type build(const a &head, const std::tuple<b...> &tail) {
    return type(std::tuple_cat(std::make_tuple(head), tail));
  }
};

namespace std {

template <typename a, typename... b>
tuple<b...> tail(const tuple<a, b...> &tpl) {

  return apply([](auto head, auto... tail) { return std::make_tuple(tail...); },
               tpl);
}
} // namespace std

#endif