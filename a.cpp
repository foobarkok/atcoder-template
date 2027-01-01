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

#define endn ('\n')

#define rep(i, n) for (int i = 0; i < (int)(n); i++)
#define rep2(i, s, n) for (int i = (s); i < (int)(n); i++)
#define ALL(x) x.begin(), x.end()

template <typename T> bool chmax(T &a, const T &b) {
  if (a < b) {
    a = b; // aをbで更新
    return true;
  }
  return false;
}
template <typename T> bool chmin(T &a, const T &b) {
  if (a > b) {
    a = b; // aをbで更新
    return true;
  }
  return false;
}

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

/*
 * 参考にしたやつ：
 * https://note.com/tau0529/n/n13e235ed7303?app_launch=false
 *
 * mysegの実装はだいたいAI
 */
namespace myseg {
template <typename T> constexpr T zero() { return 0; }
template <typename T> constexpr T one() { return 1; }
template <typename T> constexpr T return_sum(T x, T y) { return x + y; }
template <typename T> constexpr T return_mul(T x, T y) { return x * y; }
template <typename T> constexpr T return_and(T x, T y) { return x & y; }
template <typename T> constexpr T return_or(T x, T y) { return x | y; }
template <typename T> constexpr T return_xor(T x, T y) { return x ^ y; }
template <typename T> constexpr T return_min_op(T x, T y) { return min(x, y); }
template <typename T> constexpr T return_max_op(T x, T y) { return max(x, y); }
template <typename T> constexpr T return_gcd(T x, T y) { return gcd(x, y); }
template <typename T> constexpr T return_lcm(T x, T y) { return lcm(x, y); }
template <typename T> constexpr T and_e() { return ~T(0); }
template <typename T> constexpr T return_min() {
  return numeric_limits<T>::lowest();
}
template <typename T> constexpr T return_max() {
  return numeric_limits<T>::max();
}

template <typename T> using sumtree = segtree<T, return_sum<T>, zero<T>>;
template <typename T> using multree = segtree<T, return_mul<T>, one<T>>;
template <typename T>
using mintree = segtree<T, return_min_op<T>, return_max<T>>;
template <typename T>
using maxtree = segtree<T, return_max_op<T>, return_min<T>>;
template <typename T> using gcdtree = segtree<T, return_gcd<T>, zero<T>>;
template <typename T> using lcmtree = segtree<T, return_lcm<T>, one<T>>;
template <typename T> using andtree = segtree<T, return_and<T>, and_e<T>>;
template <typename T> using ortree = segtree<T, return_or<T>, zero<T>>;
template <typename T> using xortree = segtree<T, return_xor<T>, zero<T>>;

template <typename T> struct aff_op {
  T a = 1;
  T b = 0;
  constexpr bool operator==(const aff_op &) const = default;
};
template <typename T> constexpr aff_op<T> aff_id() { return {1, 0}; }
template <typename T> constexpr aff_op<T> aff_set(T v) { return {0, v}; }
template <typename T> constexpr aff_op<T> aff_add(T v) { return {1, v}; }
template <typename T> constexpr aff_op<T> aff_mul(T v) { return {v, 0}; }
template <typename T> constexpr aff_op<T> aff_make(T a, T b) { return {a, b}; }
template <typename T>
constexpr aff_op<T> aff_compose(aff_op<T> g, aff_op<T> f) {
  return {g.a * f.a, g.a * f.b + g.b};
}

template <typename T> struct upd_op {
  bool has = false;
  T val = 0;
  constexpr bool operator==(const upd_op &) const = default;
};
template <typename T> constexpr upd_op<T> upd_id() { return {false, 0}; }
template <typename T>
constexpr upd_op<T> upd_compose(upd_op<T> g, upd_op<T> f) {
  return g.has ? g : f;
}

template <typename T> struct minmax_s {
  T mn, mx;
  bool empty;
  constexpr bool operator==(const minmax_s &) const = default;
};
template <typename T> constexpr minmax_s<T> minmax_e() {
  return {numeric_limits<T>::max(), numeric_limits<T>::lowest(), true};
}
template <typename T>
constexpr minmax_s<T> minmax_op(minmax_s<T> l, minmax_s<T> r) {
  if (l.empty)
    return r;
  if (r.empty)
    return l;
  return {min(l.mn, r.mn), max(l.mx, r.mx), false};
}
template <typename T>
using minmaxtree_base = segtree<minmax_s<T>, minmax_op<T>, minmax_e<T>>;
template <typename T> struct minmaxtree : minmaxtree_base<T> {
  using Base = minmaxtree_base<T>;
  using Base::Base;
  void set(int p, T x) { Base::set(p, {x, x, false}); }
  T get(int p) const { return Base::get(p).mn; }
  pair<T, T> prod(int l, int r) const {
    auto res = Base::prod(l, r);
    return {res.mn, res.mx};
  }
};

template <typename T> struct idx_s {
  T val;
  int idx;
  constexpr bool operator==(const idx_s &) const = default;
};
template <typename T> constexpr idx_s<T> minidx_e() {
  return {numeric_limits<T>::max(), -1};
}
template <typename T> constexpr idx_s<T> minidx_op(idx_s<T> l, idx_s<T> r) {
  if (l.idx == -1)
    return r;
  if (r.idx == -1)
    return l;
  return (l.val <= r.val) ? l : r;
}
template <typename T>
using minidxtree_base = segtree<idx_s<T>, minidx_op<T>, minidx_e<T>>;
template <typename T> struct minidxtree : minidxtree_base<T> {
  using Base = minidxtree_base<T>;
  using Base::Base;
  void set(int p, T x) { Base::set(p, {x, p}); }
  T get(int p) const { return Base::get(p).val; }
  pair<T, int> prod(int l, int r) const {
    auto res = Base::prod(l, r);
    return {res.val, res.idx};
  }
};

template <typename T> constexpr idx_s<T> maxidx_e() {
  return {numeric_limits<T>::lowest(), -1};
}
template <typename T> constexpr idx_s<T> maxidx_op(idx_s<T> l, idx_s<T> r) {
  if (l.idx == -1)
    return r;
  if (r.idx == -1)
    return l;
  return (l.val >= r.val) ? l : r;
}
template <typename T>
using maxidxtree_base = segtree<idx_s<T>, maxidx_op<T>, maxidx_e<T>>;
template <typename T> struct maxidxtree : maxidxtree_base<T> {
  using Base = maxidxtree_base<T>;
  using Base::Base;
  void set(int p, T x) { Base::set(p, {x, p}); }
  T get(int p) const { return Base::get(p).val; }
  pair<T, int> prod(int l, int r) const {
    auto res = Base::prod(l, r);
    return {res.val, res.idx};
  }
};

template <typename T> struct minmaxidx_s {
  idx_s<T> mn, mx;
  bool empty;
  constexpr bool operator==(const minmaxidx_s &) const = default;
};
template <typename T> constexpr minmaxidx_s<T> minmaxidx_e() {
  return {
      {numeric_limits<T>::max(), -1}, {numeric_limits<T>::lowest(), -1}, true};
}
template <typename T>
constexpr minmaxidx_s<T> minmaxidx_op(minmaxidx_s<T> l, minmaxidx_s<T> r) {
  if (l.empty)
    return r;
  if (r.empty)
    return l;
  return {minidx_op(l.mn, r.mn), maxidx_op(l.mx, r.mx), false};
}
template <typename T>
using minmaxidxtree_base =
    segtree<minmaxidx_s<T>, minmaxidx_op<T>, minmaxidx_e<T>>;
template <typename T> struct minmaxidxtree : minmaxidxtree_base<T> {
  using Base = minmaxidxtree_base<T>;
  using Base::Base;
  void set(int p, T x) { Base::set(p, {{x, p}, {x, p}, false}); }
  T get(int p) const { return Base::get(p).mn.val; }
  pair<pair<T, int>, pair<T, int>> prod(int l, int r) const {
    auto res = Base::prod(l, r);
    return {{res.mn.val, res.mn.idx}, {res.mx.val, res.mx.idx}};
  }
};

template <typename T> constexpr T min_e() { return numeric_limits<T>::max(); }
template <typename T> constexpr T addmin_map(T f, T x) {
  return x == min_e<T>() ? min_e<T>() : x + f;
}
template <typename T>
using addmintree = lazy_segtree<T, return_min_op<T>, min_e<T>, T, addmin_map<T>,
                                return_sum<T>, zero<T>>;

template <typename T> constexpr T updmin_map(upd_op<T> f, T x) {
  return f.has ? f.val : x;
}
template <typename T>
using updmintree_base = lazy_segtree<T, return_min_op<T>, min_e<T>, upd_op<T>,
                                     updmin_map<T>, upd_compose<T>, upd_id<T>>;
template <typename T> struct updmintree : updmintree_base<T> {
  using Base = updmintree_base<T>;
  using Base::apply;
  using Base::Base;
  void apply(int p, T v) { Base::apply(p, {true, v}); }
  void apply(int l, int r, T v) { Base::apply(l, r, {true, v}); }
};

template <typename T> constexpr T max_e() {
  return numeric_limits<T>::lowest();
}
template <typename T> constexpr T addmax_map(T f, T x) {
  return x == max_e<T>() ? max_e<T>() : x + f;
}
template <typename T>
using addmaxtree = lazy_segtree<T, return_max_op<T>, max_e<T>, T, addmax_map<T>,
                                return_sum<T>, zero<T>>;

template <typename T> constexpr T updmax_map(upd_op<T> f, T x) {
  return f.has ? f.val : x;
}
template <typename T>
using updmaxtree_base = lazy_segtree<T, return_max_op<T>, max_e<T>, upd_op<T>,
                                     updmax_map<T>, upd_compose<T>, upd_id<T>>;
template <typename T> struct updmaxtree : updmaxtree_base<T> {
  using Base = updmaxtree_base<T>;
  using Base::apply;
  using Base::Base;
  void apply(int p, T v) { Base::apply(p, {true, v}); }
  void apply(int l, int r, T v) { Base::apply(l, r, {true, v}); }
};

template <typename T> struct sum_s {
  T sum;
  int len;
  constexpr bool operator==(const sum_s &) const = default;
};
template <typename T> constexpr sum_s<T> sum_e() { return {0, 0}; }
template <typename T> constexpr sum_s<T> sum_op(sum_s<T> l, sum_s<T> r) {
  return {l.sum + r.sum, l.len + r.len};
}
template <typename T> constexpr sum_s<T> addsum_map(T f, sum_s<T> x) {
  return {x.sum + f * x.len, x.len};
}
template <typename T>
using addsumtree_base = lazy_segtree<sum_s<T>, sum_op<T>, sum_e<T>, T,
                                     addsum_map<T>, return_sum<T>, zero<T>>;
template <typename T> struct addsumtree : addsumtree_base<T> {
  using Base = addsumtree_base<T>;
  explicit addsumtree(int n = 0) : Base(vector<sum_s<T>>(n, {0, 1})) {}
  using Base::Base;
  void set(int p, T x) { Base::set(p, {x, 1}); }
  T get(int p) { return Base::get(p).sum; }
  T prod(int l, int r) { return Base::prod(l, r).sum; }
};

template <typename T> constexpr sum_s<T> updsum_map(upd_op<T> f, sum_s<T> x) {
  return f.has ? sum_s<T>{f.val * x.len, x.len} : x;
}
template <typename T>
using updsumtree_base = lazy_segtree<sum_s<T>, sum_op<T>, sum_e<T>, upd_op<T>,
                                     updsum_map<T>, upd_compose<T>, upd_id<T>>;
template <typename T> struct updsumtree : updsumtree_base<T> {
  using Base = updsumtree_base<T>;
  explicit updsumtree(int n = 0) : Base(vector<sum_s<T>>(n, {0, 1})) {}
  using Base::apply;
  using Base::Base;
  void set(int p, T x) { Base::set(p, {x, 1}); }
  T get(int p) { return Base::get(p).sum; }
  T prod(int l, int r) { return Base::prod(l, r).sum; }
  void apply(int p, T v) { Base::apply(p, {true, v}); }
  void apply(int l, int r, T v) { Base::apply(l, r, {true, v}); }
};

template <typename T> constexpr sum_s<T> affsum_map(aff_op<T> f, sum_s<T> x) {
  return {f.a * x.sum + f.b * x.len, x.len};
}
template <typename T>
using affsumtree_base = lazy_segtree<sum_s<T>, sum_op<T>, sum_e<T>, aff_op<T>,
                                     affsum_map<T>, aff_compose<T>, aff_id<T>>;
template <typename T> struct affsumtree : affsumtree_base<T> {
  using Base = affsumtree_base<T>;
  explicit affsumtree(int n = 0) : Base(vector<sum_s<T>>(n, {0, 1})) {}
  using Base::Base;
  void set(int p, T x) { Base::set(p, {x, 1}); }
  T get(int p) { return Base::get(p).sum; }
  T prod(int l, int r) { return Base::prod(l, r).sum; }
  void apply_set(int l, int r, T v) { Base::apply(l, r, aff_set(v)); }
  void apply_add(int l, int r, T v) { Base::apply(l, r, aff_add(v)); }
  void apply_mul(int l, int r, T v) { Base::apply(l, r, aff_mul(v)); }
  void apply_aff(int l, int r, T a, T b) { Base::apply(l, r, aff_make(a, b)); }
};
template <typename T> struct sq_s {
  T sum, sq;
  int len;
  constexpr bool operator==(const sq_s &) const = default;
};
template <typename T> constexpr sq_s<T> sq_e() { return {0, 0, 0}; }
template <typename T> constexpr sq_s<T> sq_op(sq_s<T> l, sq_s<T> r) {
  return {l.sum + r.sum, l.sq + r.sq, l.len + r.len};
}
template <typename T> constexpr sq_s<T> addsq_map(T f, sq_s<T> x) {
  return {x.sum + f * x.len, x.sq + 2 * f * x.sum + f * f * x.len, x.len};
}
template <typename T>
using addsqtree_base = lazy_segtree<sq_s<T>, sq_op<T>, sq_e<T>, T, addsq_map<T>,
                                    return_sum<T>, zero<T>>;
template <typename T> struct addsqtree : addsqtree_base<T> {
  using Base = addsqtree_base<T>;
  explicit addsqtree(int n = 0) : Base(vector<sq_s<T>>(n, {0, 0, 1})) {}
  using Base::Base;
  void set(int p, T x) { Base::set(p, {x, x * x, 1}); }
  T get(int p) { return Base::get(p).sum; }
  T prod(int l, int r) { return Base::prod(l, r).sq; }
  T prod_sum(int l, int r) { return Base::prod(l, r).sum; }
};

template <typename T> constexpr sq_s<T> updsq_map(upd_op<T> f, sq_s<T> x) {
  return f.has ? sq_s<T>{f.val * x.len, f.val * f.val * x.len, x.len} : x;
}
template <typename T>
using updsqtree_base = lazy_segtree<sq_s<T>, sq_op<T>, sq_e<T>, upd_op<T>,
                                    updsq_map<T>, upd_compose<T>, upd_id<T>>;
template <typename T> struct updsqtree : updsqtree_base<T> {
  using Base = updsqtree_base<T>;
  explicit updsqtree(int n = 0) : Base(vector<sq_s<T>>(n, {0, 0, 1})) {}
  using Base::apply;
  using Base::Base;
  void set(int p, T x) { Base::set(p, {x, x * x, 1}); }
  T get(int p) { return Base::get(p).sum; }
  T prod(int l, int r) { return Base::prod(l, r).sq; }
  T prod_sum(int l, int r) { return Base::prod(l, r).sum; }
  void apply(int p, T v) { Base::apply(p, {true, v}); }
  void apply(int l, int r, T v) { Base::apply(l, r, {true, v}); }
};

template <typename T> constexpr sq_s<T> affsq_map(aff_op<T> f, sq_s<T> x) {
  return {f.a * x.sum + f.b * x.len,
          f.a * f.a * x.sq + 2 * f.a * f.b * x.sum + f.b * f.b * x.len, x.len};
}
template <typename T>
using affsqtree_base = lazy_segtree<sq_s<T>, sq_op<T>, sq_e<T>, aff_op<T>,
                                    affsq_map<T>, aff_compose<T>, aff_id<T>>;
template <typename T> struct affsqtree : affsqtree_base<T> {
  using Base = affsqtree_base<T>;
  explicit affsqtree(int n = 0) : Base(vector<sq_s<T>>(n, {0, 0, 1})) {}
  using Base::Base;
  void set(int p, T x) { Base::set(p, {x, x * x, 1}); }
  T get(int p) { return Base::get(p).sum; }
  T prod(int l, int r) { return Base::prod(l, r).sq; }
  T prod_sum(int l, int r) { return Base::prod(l, r).sum; }
  void apply_set(int l, int r, T v) { Base::apply(l, r, aff_set(v)); }
  void apply_add(int l, int r, T v) { Base::apply(l, r, aff_add(v)); }
  void apply_mul(int l, int r, T v) { Base::apply(l, r, aff_mul(v)); }
  void apply_aff(int l, int r, T a, T b) { Base::apply(l, r, aff_make(a, b)); }
};

template <typename T>
constexpr minmax_s<T> affminmax_map(aff_op<T> f, minmax_s<T> x) {
  if (x.empty)
    return x;
  T v1 = f.a * x.mn + f.b;
  T v2 = f.a * x.mx + f.b;
  return {min(v1, v2), max(v1, v2), false};
}
template <typename T>
using affminmaxtree_base =
    lazy_segtree<minmax_s<T>, minmax_op<T>, minmax_e<T>, aff_op<T>,
                 affminmax_map<T>, aff_compose<T>, aff_id<T>>;
template <typename T> struct affminmaxtree : affminmaxtree_base<T> {
  using Base = affminmaxtree_base<T>;
  explicit affminmaxtree(int n = 0)
      : Base(vector<minmax_s<T>>(n, {0, 0, false})) {}
  using Base::Base;
  void set(int p, T x) { Base::set(p, {x, x, false}); }
  T get(int p) { return Base::get(p).mn; }
  pair<T, T> prod(int l, int r) {
    auto res = Base::prod(l, r);
    return {res.mn, res.mx};
  }
  void apply_set(int l, int r, T v) { Base::apply(l, r, aff_set(v)); }
  void apply_add(int l, int r, T v) { Base::apply(l, r, aff_add(v)); }
  void apply_mul(int l, int r, T v) { Base::apply(l, r, aff_mul(v)); }
  void apply_aff(int l, int r, T a, T b) { Base::apply(l, r, aff_make(a, b)); }
};

template <typename T> struct all_s {
  idx_s<T> mn, mx;
  T sum;
  int len;
  int l_idx;
  bool empty;
  constexpr bool operator==(const all_s &) const = default;
};
template <typename T> constexpr all_s<T> all_e() {
  return {{numeric_limits<T>::max(), -1},
          {numeric_limits<T>::lowest(), -1},
          0,
          0,
          -1,
          true};
}
template <typename T> constexpr all_s<T> all_op(all_s<T> l, all_s<T> r) {
  if (l.empty)
    return r;
  if (r.empty)
    return l;
  return {minidx_op(l.mn, r.mn),
          maxidx_op(l.mx, r.mx),
          l.sum + r.sum,
          l.len + r.len,
          l.l_idx,
          false};
}
template <typename T> constexpr all_s<T> all_map(aff_op<T> f, all_s<T> x) {
  if (x.empty)
    return x;
  if (f.a == 0) {
    idx_s<T> v{f.b, x.l_idx};
    return {v, v, f.b * x.len, x.len, x.l_idx, false};
  }
  idx_s<T> mn{f.a * x.mn.val + f.b, x.mn.idx};
  idx_s<T> mx{f.a * x.mx.val + f.b, x.mx.idx};
  if (f.a < 0)
    swap(mn, mx);
  return {mn, mx, f.a * x.sum + f.b * x.len, x.len, x.l_idx, false};
}
template <typename T>
using alltree_base = lazy_segtree<all_s<T>, all_op<T>, all_e<T>, aff_op<T>,
                                  all_map<T>, aff_compose<T>, aff_id<T>>;
template <typename T> struct alltree : alltree_base<T> {
  using Base = alltree_base<T>;
  explicit alltree(int n = 0) : Base(make_init(n)) {}
  using Base::Base;
  void set(int p, T x) { Base::set(p, {{x, p}, {x, p}, x, 1, p, false}); }
  T get(int p) { return Base::get(p).sum; }
  void apply_set(int l, int r, T v) { Base::apply(l, r, aff_set(v)); }
  void apply_add(int l, int r, T v) { Base::apply(l, r, aff_add(v)); }
  void apply_mul(int l, int r, T v) { Base::apply(l, r, aff_mul(v)); }
  void apply_aff(int l, int r, T a, T b) { Base::apply(l, r, aff_make(a, b)); }

private:
  static vector<all_s<T>> make_init(int n) {
    vector<all_s<T>> v(n);
    for (int i = 0; i < n; ++i) {
      v[i] = {{0, i}, {0, i}, 0, 1, i, false};
    }
    return v;
  }
};
} // namespace myseg

template <typename T = int> struct DirectedIndexSetGraph {
public:
  T n; // 頂点の数
  vector<set<T>> edges;

  DirectedIndexSetGraph(const T n_) : n(n_), edges(n_) {}

  // N頂点M辺の有向グラフを標準入力から作成
  static DirectedIndexSetGraph build_from_input(const T N, const int M,
                                                const T start_index = (T)1) {
    DirectedIndexSetGraph<T> g(N);
    rep(i, M) {
      const T A = input();
      const T B = input();
      g.add_edge(A - start_index, B - start_index);
    }
    return g;
  }

  // 辺 u→v を追加
  void add_edge(const T u, const T v) { edges[u].insert(v); }
  // 辺 u→v を削除
  void erase_edge(const T u, const T v) { edges[u].erase(v); }

  /*
   * pを起点としたすべての頂点に対する最短距離(辺の個数)を求める（非再帰BFS）
   * 到達不可な点は -1
   */
  vector<T> bfs(const T p) const {
    vector<T> vs, next_vs;
    vs.push_back(p);
    T k = 0;
    vector<T> distance(n, -1);
    distance[p] = 0;
    while (!vs.empty()) {
      k++;
      for (const auto v : vs) {
        for (const auto vv : edges[v]) {
          if (distance[vv] < 0) {
            next_vs.push_back(vv);
            distance[vv] = k;
          }
        }
      }
      swap(vs, next_vs);
      next_vs.clear();
    }
    return distance;
  }

  /*
   * p から goal までの最短経路（辺数最小）を path に格納（非再帰BFS）
   * 到達できたら true、不可なら false（path は空）
   */
  bool bfs_path(const T p, const T goal, vector<T> &path) const {
    path.clear();
    vector<T> prev(n, -1);
    vector<bool> visited(n, false);
    queue<T> q;
    visited[p] = true;
    q.push(p);
    while (!q.empty()) {
      const T v = q.front();
      q.pop();
      if (v == goal)
        break;
      for (const auto vv : edges[v]) {
        if (!visited[vv]) {
          visited[vv] = true;
          prev[vv] = v;
          q.push(vv);
        }
      }
    }
    if (!visited[goal])
      return false;
    for (T cur = goal; cur != -1; cur = prev[cur]) {
      path.push_back(cur);
    }
    reverse(path.begin(), path.end());
    return true;
  }

  /*
   * pを起点とした非再帰DFS（通った辺の数を記録）
   * 未到達は -1
   */
  vector<T> dfs(const T p) const {
    vector<T> depth(n, -1);
    stack<T> st;
    depth[p] = 0;
    st.push(p);
    while (!st.empty()) {
      const T v = st.top();
      st.pop();
      for (const auto vv : edges[v]) {
        if (depth[vv] == -1) {
          depth[vv] = depth[v] + 1;
          st.push(vv);
        }
      }
    }
    return depth;
  }

  /*
   * p から goal までの経路を1つ探索し path に格納（非再帰DFS）
   * 到達できたら true、不可なら false（path は空）
   */
  bool dfs_path(const T p, const T goal, vector<T> &path) const {
    path.clear();
    vector<T> prev(n, -1);
    vector<bool> visited(n, false);
    stack<T> st;
    visited[p] = true;
    st.push(p);
    while (!st.empty()) {
      const T v = st.top();
      st.pop();
      if (v == goal)
        break;
      for (const auto vv : edges[v]) {
        if (!visited[vv]) {
          visited[vv] = true;
          prev[vv] = v;
          st.push(vv);
        }
      }
    }
    if (!visited[goal])
      return false;
    for (T cur = goal; cur != -1; cur = prev[cur]) {
      path.push_back(cur);
    }
    reverse(path.begin(), path.end());
    return true;
  }
};

template <typename T = int>
struct UndirectedIndexSetGraph : DirectedIndexSetGraph<T> {
public:
  using DirectedIndexSetGraph<T>::DirectedIndexSetGraph;

  // N頂点M辺の無向グラフを標準入力から作成
  static UndirectedIndexSetGraph build_from_input(const T N, const int M,
                                                  const T start_index = (T)1) {
    UndirectedIndexSetGraph<T> g(N);
    rep(i, M) {
      const T A = input();
      const T B = input();
      g.add_edge(A - start_index, B - start_index);
    }
    return g;
  }

  void add_edge(const T u, const T v) {
    DirectedIndexSetGraph<T>::add_edge(u, v);
    DirectedIndexSetGraph<T>::add_edge(v, u);
  }
  void erase_edge(const T u, const T v) {
    DirectedIndexSetGraph<T>::erase_edge(u, v);
    DirectedIndexSetGraph<T>::erase_edge(v, u);
  }
};

template <typename T = int, typename Cost = ll> struct CostedDirectedGraph {
public:
  T n; // 頂点の数
  vector<map<T, Cost>> edges;

  CostedDirectedGraph(const T n_) : n(n_), edges(n_) {}

  // N頂点M辺のコスト付き有向グラフを標準入力から作成
  static CostedDirectedGraph build_from_input(const T N, const int M,
                                              const T start_index = (T)1) {
    CostedDirectedGraph<T, Cost> g(N);
    rep(i, M) {
      const T A = input();
      const T B = input();
      const Cost C = input();
      g.add_edge(A - start_index, B - start_index, C);
    }
    return g;
  }

  // 辺 u→v (コスト c) を追加（既にある場合は小さい方を採用）
  void add_edge(const T u, const T v, const Cost c) {
    auto it = edges[u].find(v);
    if (it == edges[u].end()) {
      edges[u][v] = c;
    } else {
      chmin(it->second, c);
    }
  }

  // 辺 u→v を削除
  // 重複してそこに貼られてたら全部まとめて消されるため注意
  void erase_edge(const T u, const T v) { edges[u].erase(v); }

  /*
   * pを起点としたすべての頂点に対する最短距離(辺の個数)を求める（非再帰BFS）
   * 辺のコストは無視。到達不可な点は -1
   */
  vector<T> bfs(const T p) const {
    vector<T> vs, next_vs;
    vs.push_back(p);
    T k = 0;
    vector<T> distance(n, -1);
    distance[p] = 0;
    while (!vs.empty()) {
      k++;
      for (const auto v : vs) {
        for (const auto &[to, cost] : edges[v]) {
          if (distance[to] < 0) {
            next_vs.push_back(to);
            distance[to] = k;
          }
        }
      }
      swap(vs, next_vs);
      next_vs.clear();
    }
    return distance;
  }

  /*
   * p から goal までの最短経路（辺数最小）を path に格納（非再帰BFS）
   * 辺のコストは無視。到達できたら true、不可なら false（path は空）
   */
  bool bfs_path(const T p, const T goal, vector<T> &path) const {
    path.clear();
    vector<T> prev(n, -1);
    vector<bool> visited(n, false);
    queue<T> q;
    visited[p] = true;
    q.push(p);
    while (!q.empty()) {
      const T v = q.front();
      q.pop();
      if (v == goal)
        break;
      for (const auto &[to, cost] : edges[v]) {
        if (!visited[to]) {
          visited[to] = true;
          prev[to] = v;
          q.push(to);
        }
      }
    }
    if (!visited[goal])
      return false;
    for (T cur = goal; cur != -1; cur = prev[cur]) {
      path.push_back(cur);
    }
    reverse(path.begin(), path.end());
    return true;
  }

  /*
   * pを起点としたすべての頂点に対する最短距離を求める（ダイクストラ法）
   * 到達不可な点は -1（辺の重みは 0 以上であること）
   */
  vector<Cost> dijkstra(const T p) const {
    vector<Cost> dist(n, -1);
    using P = pair<Cost, T>;
    priority_queue<P, vector<P>, greater<P>> pq;
    dist[p] = 0;
    pq.push({0, p});
    while (!pq.empty()) {
      const auto [d, v] = pq.top();
      pq.pop();
      if (dist[v] < d)
        continue;
      for (const auto &[to, cost] : edges[v]) {
        if (dist[to] == -1 || d + cost < dist[to]) {
          dist[to] = d + cost;
          pq.push({dist[to], to});
        }
      }
    }
    return dist;
  }

  /*
   * p から goal までの最短経路を path に格納（ダイクストラ法）
   * 到達できたら true、不可なら false（path は空）
   */
  bool dijkstra_path(const T p, const T goal, vector<T> &path) const {
    path.clear();
    vector<Cost> dist(n, -1);
    vector<T> prev(n, -1);
    using P = pair<Cost, T>;
    priority_queue<P, vector<P>, greater<P>> pq;
    dist[p] = 0;
    pq.push({0, p});
    while (!pq.empty()) {
      const auto [d, v] = pq.top();
      pq.pop();
      if (dist[v] < d)
        continue;
      if (v == goal)
        break;
      for (const auto &[to, cost] : edges[v]) {
        if (dist[to] == -1 || d + cost < dist[to]) {
          dist[to] = d + cost;
          prev[to] = v;
          pq.push({dist[to], to});
        }
      }
    }
    if (dist[goal] == -1)
      return false;
    for (T cur = goal; cur != -1; cur = prev[cur]) {
      path.push_back(cur);
    }
    reverse(path.begin(), path.end());
    return true;
  }
};

template <typename T = int, typename Cost = ll>
struct CostedUndirectedGraph : CostedDirectedGraph<T, Cost> {
public:
  using CostedDirectedGraph<T, Cost>::CostedDirectedGraph;

  // N頂点M辺のコスト付き無向グラフを標準入力から作成
  static CostedUndirectedGraph build_from_input(const T N, const int M,
                                                const T start_index = (T)1) {
    CostedUndirectedGraph<T, Cost> g(N);
    rep(i, M) {
      const T A = input();
      const T B = input();
      const Cost C = input();
      g.add_edge(A - start_index, B - start_index, C);
    }
    return g;
  }

  // 辺 u→v (コスト c) を追加（既にある場合は小さい方を採用）
  void add_edge(const T u, const T v, const Cost c) {
    CostedDirectedGraph<T, Cost>::add_edge(u, v, c);
    CostedDirectedGraph<T, Cost>::add_edge(v, u, c);
  }

  // 辺 u→v を削除
  // 重複してそこに貼られてたら全部まとめて消されるため注意
  void erase_edge(const T u, const T v) {
    CostedDirectedGraph<T, Cost>::erase_edge(u, v);
    CostedDirectedGraph<T, Cost>::erase_edge(v, u);
  }
};

template <typename T> vector<T> input_vector(int N) {
  vector<T> a;
  a.reserve(N);
  rep(i, N) a.push_back(input_impl<T>());
  return a;
}

// clang-format off
// g++ a.cpp -std=gnu++23 -Wall -Wextra -I../lib/ac-library-master -I../lib/ -DUSE_PRECOMPILE -O2
// ftlc a.cpp -Wall -Wno-unused-function -Wextra -D__STRICT_ANSI__ -I../lib/ac-library-master -I../lib/ -I../lib/for_ftlc/
// clang-format on

using mint = modint998244353;

int main(void) {
  cin.tie(nullptr);
  ios::sync_with_stdio(false);

  ;

  return 0;
}
