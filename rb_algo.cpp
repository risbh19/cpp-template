// rb_algo.cpp
// Binary search on answer. ok(x) must be monotone.
// rb_bs_first_true(lo, hi, ok): smallest x in [lo, hi] with ok(x) true; returns hi+1 if none | O(log(hi-lo) * cost(ok))
//   ll ans = rb_bs_first_true(1, 1e9, [&](ll x) { return can(x); });
// rb_bs_last_true: largest x with ok(x) true (ok goes true...false); returns lo-1 if none.
template<class F> ll rb_bs_first_true(ll lo, ll hi, F ok) {
    while (lo <= hi) { ll mid = lo + (hi - lo) / 2; if (ok(mid)) hi = mid - 1; else lo = mid + 1; }
    return lo;
}
template<class F> ll rb_bs_last_true(ll lo, ll hi, F ok) {
    while (lo <= hi) { ll mid = lo + (hi - lo) / 2; if (ok(mid)) lo = mid + 1; else hi = mid - 1; }
    return hi;
}
// Real-valued answers: run a fixed 100 iterations (for(int it=0;it<100;it++){ mid=(lo+hi)/2; ... }). Never compare doubles with ==.

// Two pointers: count subarrays with sum <= K, requires a[i] >= 0 | O(n)
ll rb_count_sub_leq(const vll& a, ll K) {
    ll cnt = 0, sum = 0; int l = 0;
    for (int r = 0; r < (int)a.size(); r++) {
        sum += a[r];
        while (sum > K && l <= r) sum -= a[l++];
        cnt += r - l + 1;
    }
    return cnt;
}
// Sliding window: max sum of any window of exactly k elements (1 <= k <= n) | O(n)
ll rb_max_window_sum(const vll& a, int k) {
    ll cur = 0, best; int n = a.size();
    for (int i = 0; i < k; i++) cur += a[i];
    best = cur;
    for (int i = k; i < n; i++) { cur += a[i] - a[i - k]; best = max(best, cur); }
    return best;
}

// Coordinate compression: replaces a[] with ranks 0..k-1 and returns the sorted unique values | O(n log n)
// auto vals = rb_compress(a);   original value of rank r = vals[r]
template<class T> vector<T> rb_compress(vector<T>& a) {
    vector<T> vals = a; sort(all(vals)); vals.erase(unique(all(vals)), vals.end());
    for (auto& x : a) x = lower_bound(all(vals), x) - vals.begin();
    return vals;
}

// Bitmask tricks (use 1LL << k for k >= 31!)
inline int rb_popcount(ull x) { return __builtin_popcountll(x); }
inline ull rb_lowbit(ull x) { return x & -x; }                       // lowest set bit value, 0 for x = 0
inline int rb_msb(ull x) { return x ? 63 - __builtin_clzll(x) : -1; }  // index of highest set bit; ctz/clz of 0 is UB, guarded here
// Check / set / clear / toggle bit i:  (x >> i & 1), x |= 1LL << i, x &= ~(1LL << i), x ^= 1LL << i
// All submasks of m (including m and 0):  for (int s = m; ; s = (s - 1) & m) { /* use s */ if (s == 0) break; }
// Enumerating submasks of every mask is O(3^n). Use for n <= ~15-17.

// Meet in the middle: count subsets of a with sum == T, n <= ~40 | O(2^(n/2) * n)
// Values small enough that sums of 20 items fit in ll.
vll rb_subset_sums(const vll& a, int l, int r) {
    vll s{0};
    for (int i = l; i < r; i++) { int m = s.size(); for (int j = 0; j < m; j++) s.push_back(s[j] + a[i]); }
    return s;
}
ll rb_mitm_count_eq(const vll& a, ll T) {
    int n = a.size(), h = n / 2;
    vll L = rb_subset_sums(a, 0, h), R = rb_subset_sums(a, h, n); sort(all(R));
    ll cnt = 0;
    for (ll x : L) cnt += upper_bound(all(R), T - x) - lower_bound(all(R), T - x);
    return cnt;
}

// Custom comparators (copy-paste patterns):
//   sort(all(v), [](const pii& a, const pii& b) { if (a.first != b.first) return a.first < b.first; return a.second > b.second; });
//   vi id(n); iota(all(id), 0); sort(all(id), [&](int i, int j) { return a[i] < a[j]; });  // sort indices by value (stable_sort if ties matter)
// RULE: comparator must be a STRICT weak order. Use <, never <=, or sort can crash / loop forever.
