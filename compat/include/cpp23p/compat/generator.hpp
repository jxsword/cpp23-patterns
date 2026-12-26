#pragma once
// 惰性序列：std::generator（libstdc++14+/MSVC14.52+）或自写 coroutine generator 垫片。
#include <coroutine>
#include <exception>
#include <iterator>
#include <utility>
#if __has_include(<generator>) && defined(__cpp_lib_generator)
#include <generator>
namespace cpp23p::compat {
template <class T> using generator = std::generator<T>;
}  // namespace cpp23p::compat
#else
namespace cpp23p::compat {
template <class T> class generator {
public:
  struct promise_type {
    T current{};
    std::exception_ptr eptr;
    generator get_return_object() { return generator{std::coroutine_handle<promise_type>::from_promise(*this)}; }
    std::suspend_always initial_suspend() noexcept { return {}; }
    std::suspend_always final_suspend() noexcept { return {}; }
    std::suspend_always yield_value(T v) { current = std::move(v); return {}; }
    void return_void() {}
    void unhandled_exception() { eptr = std::current_exception(); }
  };
  struct iterator {
    std::coroutine_handle<promise_type> h{};
    iterator& operator++() { h.resume(); return *this; }
    T operator*() const { return h.promise().current; }   // 返回拷贝，避免悬挂
    bool operator==(std::default_sentinel_t) const { return !h || h.done(); }
    bool operator!=(std::default_sentinel_t s) const { return !(*this == s); }
  };
  iterator begin() { h_.resume(); return iterator{h_}; }
  std::default_sentinel_t end() { return {}; }
  generator(const generator&) = delete;
  generator& operator=(const generator&) = delete;
  generator(generator&& o) noexcept : h_(std::exchange(o.h_, {})) {}
  ~generator() { if (h_) h_.destroy(); }
private:
  explicit generator(std::coroutine_handle<promise_type> h) : h_(h) {}
  std::coroutine_handle<promise_type> h_{};
};
}  // namespace cpp23p::compat
#endif
