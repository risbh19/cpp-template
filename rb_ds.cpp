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
