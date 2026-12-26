#pragma once
// 值语义错误通道：C++23 完整 STL 下自动切到 std::expected，否则用最小垫片。
#include <optional>
#include <type_traits>
#include <utility>
#if __has_include(<expected>) && defined(__cpp_lib_expected)
#include <expected>
namespace cpp23p::compat {
template <class T, class E> using expected = std::expected<T, E>;
template <class E> using unexpected_t = std::unexpected<E>;
template <class E> auto unexpected(E e) { return std::unexpected<E>(std::move(e)); }
}  // namespace cpp23p::compat
#else
namespace cpp23p::compat {
template <class E> struct unexpected_t { E err; };
template <class E> auto unexpected(E e) { return unexpected_t<std::decay_t<E>>{std::move(e)}; }
template <class T, class E> class expected {
public:
  expected(T v) : val_(std::move(v)), ok_(true) {}
  expected(unexpected_t<E> u) : err_(std::move(u.err)), ok_(false) {}
  explicit operator bool() const noexcept { return ok_; }
  bool has_value() const noexcept { return ok_; }
  T& operator*() { return *val_; }
  const T& operator*() const { return *val_; }
  T* operator->() { return &*val_; }
  const T* operator->() const { return &*val_; }
  T& value() { return *val_; }
  const T& value() const { return *val_; }
  const E& error() const { return err_; }
private:
  std::optional<T> val_;
  E err_{};
  bool ok_ = false;
};
}  // namespace cpp23p::compat
#endif
