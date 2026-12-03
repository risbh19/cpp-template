// rb_ds.cpp
// rb_DSU: path halving (iterative path compression) + union by size | ~O(alpha(n)) per op
// rb_DSU d(n); d.unite(a, b); d.same(a, b); d.comps -> number of components
struct rb_DSU {
    vi p, s; int comps;
    rb_DSU(int n = 0) { init(n); }
    void init(int n) { p.resize(n); iota(all(p), 0); s.assign(n, 1); comps = n; }
    int find(int x) { while (p[x] != x) { p[x] = p[p[x]]; x = p[x]; } return x; }
    bool unite(int x, int y) {  // false if already connected
        x = find(x); y = find(y);
        if (x == y) return false;
        if (s[x] < s[y]) swap(x, y);
        p[y] = x; s[x] += s[y]; comps--; return true;
    }
    bool same(int x, int y) { return find(x) == find(y); }
    int size(int x) { return s[find(x)]; }
};

// rb_BIT: Fenwick, 0-indexed API | update/query O(log n)
// rb_BIT<ll> bit(n); bit.add(i, v); bit.range(l, r) = sum a[l..r] inclusive
template<class T> struct rb_BIT {
    int n; vector<T> t;
    rb_BIT(int n_ = 0) : n(n_), t(n_ + 1, T()) {}
    void add(int i, T v) { for (++i; i <= n; i += i & -i) t[i] += v; }  // i must be in [0, n)
    T pre(int i) const { T r = T(); for (++i; i > 0; i -= i & -i) r += t[i]; return r; }  // sum a[0..i], pre(-1) = 0
    T range(int l, int r) const { return l > r ? T() : pre(r) - pre(l - 1); }
};

// rb_Seg: iterative segment tree, point set + range query on [l, r) | O(log n) each
// Any associative f (non-commutative OK). Sum: rb_Seg st(n, 0LL, [](ll a, ll b){ return a + b; });
// Min: rb_Seg st(n, (ll)INF, [](ll a, ll b){ return min(a, b); });  st.build(a); st.set(i, v); st.query(l, r);
template<class T, class F> struct rb_Seg {
    int n; T id; F f; vector<T> t;
    rb_Seg(int n_, T id_, F f_) : n(n_), id(id_), f(f_), t(2 * n_, id_) {}
    void build(const vector<T>& a) {
        for (int i = 0; i < n; i++) t[n + i] = a[i];
        for (int i = n - 1; i > 0; i--) t[i] = f(t[2 * i], t[2 * i + 1]);
    }
    void set(int i, T v) { for (t[i += n] = v; i > 1; i >>= 1) t[i >> 1] = f(t[i & ~1], t[i | 1]); }
    T query(int l, int r) {  // empty range (l >= r) returns id
        T a = id, b = id;
        for (l += n, r += n; l < r; l >>= 1, r >>= 1) {
            if (l & 1) a = f(a, t[l++]);
            if (r & 1) b = f(t[--r], b);
        }
        return f(a, b);
    }
};

// rb_LazySeg: range ADD + range SUM, inclusive [l, r] | O(log n) each. Needs n >= 1.
// rb_LazySeg ls(n); ls.build(a); ls.add(l, r, v); ls.query(l, r);
// To get "range assign" or "range min": change apply() and the combine lines (sum[x] = ...).
struct rb_LazySeg {
    int n; vll sum, lz;
    rb_LazySeg(int n_ = 1) : n(n_), sum(4 * n_ + 4, 0), lz(4 * n_ + 4, 0) {}
    void build(const vll& a) { build(1, 0, n - 1, a); }
    void add(int l, int r, ll v) { add(1, 0, n - 1, l, r, v); }
    ll query(int l, int r) { return query(1, 0, n - 1, l, r); }
private:
    void build(int x, int l, int r, const vll& a) {
        if (l == r) { sum[x] = a[l]; return; }
        int m = (l + r) / 2; build(2 * x, l, m, a); build(2 * x + 1, m + 1, r, a);
        sum[x] = sum[2 * x] + sum[2 * x + 1];
    }
    void apply(int x, int l, int r, ll v) { sum[x] += v * (r - l + 1); lz[x] += v; }
    void push(int x, int l, int r) {
        if (!lz[x]) return;
        int m = (l + r) / 2; apply(2 * x, l, m, lz[x]); apply(2 * x + 1, m + 1, r, lz[x]); lz[x] = 0;
    }
    void add(int x, int l, int r, int ql, int qr, ll v) {
        if (qr < l || r < ql) return;
        if (ql <= l && r <= qr) { apply(x, l, r, v); return; }
        push(x, l, r); int m = (l + r) / 2;
        add(2 * x, l, m, ql, qr, v); add(2 * x + 1, m + 1, r, ql, qr, v);
        sum[x] = sum[2 * x] + sum[2 * x + 1];
    }
    ll query(int x, int l, int r, int ql, int qr) {
        if (qr < l || r < ql) return 0;
        if (ql <= l && r <= qr) return sum[x];
        push(x, l, r); int m = (l + r) / 2;
        return query(2 * x, l, m, ql, qr) + query(2 * x + 1, m + 1, r, ql, qr);
    }
};

// rb_Sparse: sparse table for IDEMPOTENT ops (min, max, gcd) | build O(n log n), query O(1), inclusive [l, r]
// rb_Sparse sp(a, [](int x, int y){ return min(x, y); }); sp.query(l, r);
// NOT valid for sum (overlapping ranges double count).
template<class T, class F> struct rb_Sparse {
    vector<vector<T>> t; F f;
    rb_Sparse(const vector<T>& a, F f_) : f(f_) {
        int n = a.size(), K = 1; while ((1 << K) <= n) K++;
        t.assign(K, vector<T>(n)); t[0] = a;
        for (int k = 1; k < K; k++)
            for (int i = 0; i + (1 << k) <= n; i++) t[k][i] = f(t[k - 1][i], t[k - 1][i + (1 << (k - 1))]);
    }
    T query(int l, int r) const { int k = 31 - __builtin_clz(r - l + 1); return f(t[k][l], t[k][r - (1 << k) + 1]); }
};

// Monotonic stack: next strictly greater index (n if none) | O(n) | auto ng = rb_next_greater(a);
template<class T> vi rb_next_greater(const vector<T>& a) {
    int n = a.size(); vi r(n, n), st;
    for (int i = 0; i < n; i++) {
        while (!st.empty() && a[st.back()] < a[i]) { r[st.back()] = i; st.pop_back(); }
        st.push_back(i);
    }
    return r;
}
// previous strictly smaller index (-1 if none) | O(n)
template<class T> vi rb_prev_smaller(const vector<T>& a) {
    int n = a.size(); vi r(n, -1), st;
    for (int i = 0; i < n; i++) {
        while (!st.empty() && a[st.back()] >= a[i]) st.pop_back();
        r[i] = st.empty() ? -1 : st.back(); st.push_back(i);
    }
    return r;
}
// Monotonic deque: max of every window of size k (k >= 1) | O(n) | rb_window_max(a, 3)
template<class T> vector<T> rb_window_max(const vector<T>& a, int k) {
    vector<T> r; deque<int> dq;
    for (int i = 0; i < (int)a.size(); i++) {
        while (!dq.empty() && a[dq.back()] <= a[i]) dq.pop_back();
        dq.push_back(i);
        if (dq.front() <= i - k) dq.pop_front();
        if (i >= k - 1) r.push_back(a[dq.front()]);
    }
    return r;
}

// Prefix sums. rb_prefix: p[i+1] = p[i] + a[i]; sum of [l, r) = p[r] - p[l] | O(n)
vll rb_prefix(const vll& a) { vll p(a.size() + 1, 0); for (size_t i = 0; i < a.size(); i++) p[i + 1] = p[i] + a[i]; return p; }

// rb_Pref2D: rectangle sums, inclusive corners | build O(nm), query O(1)
// rb_Pref2D pf(grid); pf.query(r1, c1, r2, c2);
struct rb_Pref2D {
    int n, m; vector<vll> p;
    rb_Pref2D(const vector<vll>& a) : n(a.size()), m(n ? a[0].size() : 0), p(n + 1, vll(m + 1, 0)) {
        for (int i = 0; i < n; i++) for (int j = 0; j < m; j++)
            p[i + 1][j + 1] = a[i][j] + p[i][j + 1] + p[i + 1][j] - p[i][j];
    }
    ll query(int r1, int c1, int r2, int c2) const {
        return p[r2 + 1][c2 + 1] - p[r1][c2 + 1] - p[r2 + 1][c1] + p[r1][c1];
    }
};

// rb_Diff: difference array, range add then one pass to rebuild | add O(1), build O(n)
// rb_Diff df(n); df.add(l, r, v); vll a = df.build();   // l..r inclusive, 0 <= l <= r < n
struct rb_Diff {
    vll d;
    rb_Diff(int n) : d(n + 1, 0) {}
    void add(int l, int r, ll v) { d[l] += v; d[r + 1] -= v; }
    vll build() const { vll a(d.size() - 1); ll c = 0; for (size_t i = 0; i < a.size(); i++) { c += d[i]; a[i] = c; } return a; }
};
