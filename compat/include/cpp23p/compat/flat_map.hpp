#pragma once
// 有序关联容器：std::flat_map（libstdc++15+/MSVC14.51+）或 sorted-vector 垫片。
#include <algorithm>
#include <utility>
#include <vector>
#if __has_include(<flat_map>) && defined(__cpp_lib_flat_map)
#include <flat_map>
namespace cpp23p::compat {
template <class K, class V> using flat_map = std::flat_map<K, V>;
}  // namespace cpp23p::compat
#else
namespace cpp23p::compat {
template <class K, class V> class flat_map {
public:
  V& operator[](const K& k) {
    auto it = std::lower_bound(data_.begin(), data_.end(), k,
      [](const auto& p, const K& key) { return p.first < key; });
    if (it != data_.end() && it->first == k) return it->second;
    return data_.insert(it, {k, V{}})->second;
  }
  std::size_t size() const noexcept { return data_.size(); }
  auto begin() { return data_.begin(); }
  auto end() { return data_.end(); }
private:
  std::vector<std::pair<K, V>> data_;
};
}  // namespace cpp23p::compat
#endif
