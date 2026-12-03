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
};
