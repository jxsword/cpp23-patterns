#pragma once
// 多维非拥有视图：std::mdspan（libstdc++16+/MSVC14.51+）或最小二维垫片。
#include <cstddef>
#include <span>
#if __has_include(<mdspan>) && defined(__cpp_lib_mdspan)
#include <mdspan>
namespace cpp23p::compat {
template <class T, std::size_t R, std::size_t C> using mdspan2 = std::mdspan<T, std::extents<std::size_t, R, C>>;
}  // namespace cpp23p::compat
#else
namespace cpp23p::compat {
template <class T, std::size_t R, std::size_t C> class mdspan2 {
public:
  explicit mdspan2(T* p) : p_(p) {}
  T& operator()(std::size_t r, std::size_t c) const { return p_[r * C + c]; }
  static constexpr std::size_t extent(int d) { return d == 0 ? R : C; }
private:
  T* p_;
};
}  // namespace cpp23p::compat
#endif
