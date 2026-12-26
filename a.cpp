// https://github.com/foobarkok/atcoder-template

#ifdef USE_PRECOMPILE
#include "all.hpp"
#else
#include <atcoder/all>
#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
#endif

using ll = long long;
using ull = unsigned long long;
using lll = __int128;
using ulll = unsigned __int128;
using namespace std;
using namespace atcoder;

#define rep(i, n) for (int i = 0; i < (int)(n); i++)
#define rep2(i, s, n) for (int i = (s); i < (int)(n); i++)

#define endn ('\n')

inline std::ostream &operator<<(std::ostream &os, ulll value) {
  std::ostream::sentry s(os);
  if (!s)
    return os;

  if (value == 0) {
    return os << '0';
  }

  char buf[40]; // 2^128 - 1 は最大39桁
  int idx = 0;
  while (value > 0) {
    buf[idx++] = static_cast<char>('0' + (value % 10));
    value /= 10;
  }

  std::string out;
  out.reserve(idx);
  while (idx > 0) {
    out.push_back(buf[--idx]);
  }
  return os << out;
}

inline std::ostream &operator<<(std::ostream &os, lll value) {
  std::ostream::sentry s(os);
  if (!s)
    return os;

  if (value < 0) {
    // INT128_MIN の直接反転によるオーバーフローを避けるため
    // unsignedに変換して反転
    ulll abs_val = ~static_cast<ulll>(value) + 1;
    return os << '-' << abs_val;
  }
  return os << static_cast<ulll>(value);
}

inline std::istream &operator>>(std::istream &is, ulll &value) {
  std::istream::sentry s(is);
  if (!s)
    return is;

  char ch;
  if (!is.get(ch)) {
    is.setstate(std::ios::failbit);
    return is;
  }

  if (ch == '-') {
    is.setstate(std::ios::failbit);
    return is;
  }
  if (ch == '+') {
    if (!is.get(ch)) {
      is.setstate(std::ios::failbit);
      return is;
    }
  }

  if (ch < '0' || ch > '9') {
    is.unget();
    is.setstate(std::ios::failbit);
    return is;
  }

  constexpr ulll max_val = ~static_cast<ulll>(0);
  ulll result = 0;
  bool overflow = false;

  while (true) {
    if (ch < '0' || ch > '9') {
      is.unget();
      break;
    }
    unsigned int digit = static_cast<unsigned int>(ch - '0');
    if (!overflow) {
      if (result > (max_val - digit) / 10) {
        overflow = true;
        result = max_val;
      } else {
        result = result * 10 + digit;
      }
    }
    if (!is.get(ch)) {
      break;
    }
  }

  if (overflow) {
    is.setstate(std::ios::failbit);
  }
  value = result;
  return is;
}

inline std::istream &operator>>(std::istream &is, lll &value) {
  std::istream::sentry s(is);
  if (!s)
    return is;

  char ch;
  if (!is.get(ch)) {
    is.setstate(std::ios::failbit);
    return is;
  }

  bool negative = false;
  if (ch == '-') {
    negative = true;
    if (!is.get(ch)) {
      is.setstate(std::ios::failbit);
      return is;
    }
  } else if (ch == '+') {
    if (!is.get(ch)) {
      is.setstate(std::ios::failbit);
      return is;
    }
  }

  if (ch < '0' || ch > '9') {
    is.unget();
    is.setstate(std::ios::failbit);
    return is;
  }

  // 絶対値の上限: 正なら 2^127 - 1、負なら 2^127
  constexpr ulll pos_max = (static_cast<ulll>(1) << 127) - 1;
  constexpr ulll neg_max = static_cast<ulll>(1) << 127;
  const ulll limit = negative ? neg_max : pos_max;

  ulll abs_result = 0;
  bool overflow = false;

  while (true) {
    if (ch < '0' || ch > '9') {
      is.unget();
      break;
    }
    unsigned int digit = static_cast<unsigned int>(ch - '0');
    if (!overflow) {
      if (abs_result > (limit - digit) / 10) {
        overflow = true;
      } else {
        abs_result = abs_result * 10 + digit;
      }
    }
    if (!is.get(ch)) {
      break;
    }
  }

  if (overflow) {
    is.setstate(std::ios::failbit);
    value =
        negative ? static_cast<lll>(~neg_max + 1) : static_cast<lll>(pos_max);
    return is;
  }

  value = negative ? static_cast<lll>(~abs_result + 1)
                   : static_cast<lll>(abs_result);
  return is;
}

template <typename T> T input_impl() {
  T x;
  cin >> x;
  return x;
};
struct InputProxy {
  template <typename T> operator T() const { return input_impl<T>(); }
};
InputProxy input() { return {}; }

/*
- [0, n) の範囲内の値を扱う set
- O(N) 程度の空間計算量と引き換えに insert / erase / contain / next / prev
が高速（約 O(log_64 N)）
- next(it): it 以上の最小の要素（なければ -1）
- prev(it): it 以下の最大の要素（なければ -1）
*/
struct DenseSet {
  vector<vector<uint64_t>> masks;
  int n_;

  DenseSet(int n) : n_(max(0, n)) {
    if (n_ == 0)
      return;
    int sz = (n_ + 63) / 64;
    while (true) {
      masks.push_back(vector<uint64_t>(sz, 0ULL));
      if (sz == 1)
        break;
      sz = (sz + 63) / 64;
    }
  }

  void insert(int x) {
    if (x < 0 || x >= n_ || masks.empty())
      return;
    int cur = x;
    rep(d, masks.size()) {
      masks[d][cur / 64] |= (1ULL << (cur % 64));
      cur >>= 6;
    }
  }

  void erase(int x) {
    if (x < 0 || x >= n_ || masks.empty())
      return;
    int cur = x;
    rep(d, masks.size()) {
      int w_idx = cur / 64;
      masks[d][w_idx] &= ~(1ULL << (cur % 64));
      if (masks[d][w_idx] != 0ULL)
        break;
      cur = w_idx;
    }
  }

  bool contain(int x) const {
    if (x < 0 || x >= n_ || masks.empty())
      return false;
    return ((masks[0][x / 64] >> (x % 64)) & 1ULL) != 0ULL;
  }

  // x 以上の最小の要素。なければ -1
  int next(int x) const {
    if (masks.empty() || x >= n_)
      return -1;
    if (x < 0)
      x = 0;

    int w_idx = x / 64;
    int offset = x % 64;
    uint64_t w = masks[0][w_idx] & (~0ULL << offset);
    if (w != 0ULL) {
      int res = (w_idx << 6) + __builtin_ctzll(w);
      return res < n_ ? res : -1;
    }

    int cur = w_idx + 1;
    rep(d, masks.size()) {
      while (true) {
        int dw = cur / 64;
        if (dw >= (int)masks[d].size())
          return -1;
        int doff = cur % 64;
        uint64_t mw = masks[d][dw] & (~0ULL << doff);
        if (mw != 0ULL) {
          int pos = (dw << 6) + __builtin_ctzll(mw);
          for (int k = d - 1; k >= 0; --k) {
            pos = (pos << 6) + __builtin_ctzll(masks[k][pos]);
          }
          return pos < n_ ? pos : -1;
        }
        cur = (dw + 1) << 6;
      }
    }
    return -1;
  }

  // x 以下の最大の要素。なければ -1
  int prev(int x) const {
    if (masks.empty() || x < 0)
      return -1;
    if (x >= n_)
      x = n_ - 1;

    int w_idx = x / 64;
    int offset = x % 64;
    uint64_t w = masks[0][w_idx] & (~0ULL >> (63 - offset));
    if (w != 0ULL) {
      return (w_idx << 6) + (63 - __builtin_clzll(w));
    }

    int cur = w_idx;
    rep(d, masks.size()) {
      while (cur > 0) {
        int prev_bit = cur - 1;
        int dw = prev_bit / 64;
        int doff = prev_bit % 64;
        uint64_t mw = masks[d][dw] & (~0ULL >> (63 - doff));
        if (mw != 0ULL) {
          int pos = (dw << 6) + (63 - __builtin_clzll(mw));
          for (int k = d - 1; k >= 0; --k) {
            pos = (pos << 6) + (63 - __builtin_clzll(masks[k][pos]));
          }
          return pos;
        }
        if (dw == 0)
          break;
        cur = dw << 6;
      }
      cur = 0;
    }
    return -1;
  }
};

/*
 * sortedcontainersをc++でも使いたかっただけ
 */
namespace sorted_detail {

template <class T, class Compare> struct PairCompare {
  Compare comp{};

  PairCompare() = default;
  explicit PairCompare(Compare comp_) : comp(std::move(comp_)) {}

  bool operator()(const pair<T, ull> &a, const pair<T, ull> &b) const {
    if (comp(a.first, b.first))
      return true;
    if (comp(b.first, a.first))
      return false;
    return a.second < b.second;
  }
};

template <class T, class Compare>
using ordered_set =
    __gnu_pbds::tree<T, __gnu_pbds::null_type, Compare, __gnu_pbds::rb_tree_tag,
                     __gnu_pbds::tree_order_statistics_node_update>;

} // namespace sorted_detail

template <class T, class Compare = less<T>> class SortedList {
private:
  using key_type = pair<T, ull>;

  using tree_type =
      sorted_detail::ordered_set<key_type,
                                 sorted_detail::PairCompare<T, Compare>>;

  static constexpr ull ID_LIMIT = numeric_limits<ull>::max();

  tree_type data;
  ull next_id = 0;

  int normalize_index(int index) const {
    const int n = size();

    if (index < 0)
      index += n;

    if (index < 0 || index >= n) {
      throw out_of_range("SortedList index out of range");
    }

    return index;
  }

  // valueと等しい要素のうち最初の要素
  typename tree_type::const_iterator lower_bound_key(const T &value) const {
    return data.lower_bound(key_type{value, 0});
  }

  // valueと等しい要素をすべて飛ばした位置
  typename tree_type::const_iterator upper_bound_key(const T &value) const {
    return data.lower_bound(key_type{value, ID_LIMIT});
  }

  bool equivalent(const T &a, const T &b) const {
    const auto comp = data.get_cmp_fn().comp;
    return !comp(a, b) && !comp(b, a);
  }

public:
  // Tだけを取り出すイテレータ
  class const_iterator {
  private:
    friend class SortedList;

    typename tree_type::const_iterator it;

    explicit const_iterator(typename tree_type::const_iterator it_) : it(it_) {}

  public:
    using iterator_category = bidirectional_iterator_tag;
    using value_type = T;
    using difference_type = ptrdiff_t;
    using pointer = const T *;
    using reference = const T &;

    const_iterator() = default;

    reference operator*() const { return it->first; }

    pointer operator->() const { return addressof(it->first); }

    const_iterator &operator++() {
      ++it;
      return *this;
    }

    const_iterator operator++(int) {
      auto tmp = *this;
      ++(*this);
      return tmp;
    }

    const_iterator &operator--() {
      --it;
      return *this;
    }

    const_iterator operator--(int) {
      auto tmp = *this;
      --(*this);
      return tmp;
    }

    friend bool operator==(const const_iterator &a, const const_iterator &b) {
      return a.it == b.it;
    }

    friend bool operator!=(const const_iterator &a, const const_iterator &b) {
      return !(a == b);
    }
  };

  // コンストラクタ
  SortedList() = default;

  explicit SortedList(const Compare &comp)
      : data(typename tree_type::cmp_fn{comp}) {}

  explicit SortedList(const vector<T> &values, const Compare &comp = Compare())
      : data(typename tree_type::cmp_fn{comp}) {
    for (const auto &value : values) {
      add(value);
    }
  }

  explicit SortedList(vector<T> &&values, const Compare &comp = Compare())
      : data(typename tree_type::cmp_fn{comp}) {
    for (auto &value : values) {
      add(std::move(value));
    }
  }

  // サイズ
  int size() const { return static_cast<int>(data.size()); }

  bool empty() const { return data.empty(); }

  // インデックスアクセス
  const T &at(int index) const {
    index = normalize_index(index);
    return data.find_by_order(index)->first;
  }

  const T &operator[](int index) const { return at(index); }

  // 要素追加
  void add(const T &value) {
    if (next_id == ID_LIMIT) {
      throw overflow_error("SortedList unique ID exhausted");
    }

    data.insert(key_type{value, next_id});
    ++next_id;
  }

  void add(T &&value) {
    if (next_id == ID_LIMIT) {
      throw overflow_error("SortedList unique ID exhausted");
    }

    data.insert(key_type{std::move(value), next_id});
    ++next_id;
  }

  // 要素削除（存在しなくてもエラーにしない）
  bool discard(const T &value) {
    auto it = lower_bound_key(value);

    if (it == data.end() || !equivalent(it->first, value)) {
      return false;
    }

    data.erase(it);
    return true;
  }

  // 要素削除（存在しなければ例外）
  void remove(const T &value) {
    if (!discard(value)) {
      throw out_of_range("SortedList value not found");
    }
  }

  // 要素の存在確認
  bool contain(const T &value) const {
    auto it = lower_bound_key(value);

    return it != data.end() && equivalent(it->first, value);
  }

  // 要素を取り出して削除
  T pop(int index = -1) {
    index = normalize_index(index);

    auto it = data.find_by_order(index);

    T result = it->first;
    data.erase(it);

    return result;
  }

  // 二分探索
  int bisect_left(const T &value) const {
    return static_cast<int>(data.order_of_key(key_type{value, 0}));
  }

  int bisect_right(const T &value) const {
    return static_cast<int>(data.order_of_key(key_type{value, ID_LIMIT}));
  }

  // lower_bound / upper_bound
  const_iterator lower_bound(const T &value) const {
    return const_iterator(lower_bound_key(value));
  }

  const_iterator upper_bound(const T &value) const {
    return const_iterator(upper_bound_key(value));
  }

  // イテレーション
  const_iterator begin() const { return const_iterator(data.begin()); }

  const_iterator end() const { return const_iterator(data.end()); }
};

template <class T, class Compare = less<T>> class SortedSet {
private:
  using tree_type = sorted_detail::ordered_set<T, Compare>;

  tree_type data;

  int normalize_index(int index) const {
    const int n = size();

    if (index < 0)
      index += n;

    if (index < 0 || index >= n) {
      throw out_of_range("SortedSet index out of range");
    }

    return index;
  }

  bool equivalent(const T &a, const T &b) const {
    const auto comp = data.get_cmp_fn();
    return !comp(a, b) && !comp(b, a);
  }

public:
  using const_iterator = typename tree_type::const_iterator;

  SortedSet() = default;

  explicit SortedSet(const Compare &comp) : data(comp) {}

  explicit SortedSet(const vector<T> &values, const Compare &comp = Compare())
      : data(comp) {
    for (const auto &value : values) {
      add(value);
    }
  }

  explicit SortedSet(vector<T> &&values, const Compare &comp = Compare())
      : data(comp) {
    for (auto &value : values) {
      add(std::move(value));
    }
  }

  int size() const { return static_cast<int>(data.size()); }

  bool empty() const { return data.empty(); }

  const T &at(int index) const {
    index = normalize_index(index);
    return *data.find_by_order(index);
  }

  const T &operator[](int index) const { return at(index); }

  bool add(const T &value) { return data.insert(value).second; }

  bool add(T &&value) { return data.insert(std::move(value)).second; }

  bool discard(const T &value) { return data.erase(value) != 0; }

  void remove(const T &value) {
    if (!discard(value)) {
      throw out_of_range("SortedSet value not found");
    }
  }

  bool contain(const T &value) const { return data.find(value) != data.end(); }

  T pop(int index = -1) {
    index = normalize_index(index);

    auto it = data.find_by_order(index);

    T result = *it;
    data.erase(it);

    return result;
  }

  int bisect_left(const T &value) const {
    return static_cast<int>(data.order_of_key(value));
  }

  int bisect_right(const T &value) const {
    int result = bisect_left(value);

    auto it = data.lower_bound(value);

    if (it != data.end() && equivalent(*it, value)) {
      ++result;
    }

    return result;
  }

  // lower_bound / upper_bound
  const_iterator lower_bound(const T &value) const {
    return data.lower_bound(value);
  }

  const_iterator upper_bound(const T &value) const {
    return data.upper_bound(value);
  }

  const_iterator begin() const { return data.begin(); }

  const_iterator end() const { return data.end(); }
};

// clang-format off
// g++ a.cpp -std=gnu++23 -H -Wall -Wextra -I ../lib/ac-library-master -I ../lib/ -D USE_PRECOMPILE -O2
// clang-format on

int main(void) {
  cin.tie(nullptr);
  ios::sync_with_stdio(false);

  ;

  return 0;
}
