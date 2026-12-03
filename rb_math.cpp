// rb_math.cpp
// rb_pow: a^e mod m | O(log e) | rb_pow(2, 10, MOD). Needs m <= ~3e9 (a*a must fit in ll), e >= 0.
// Edge: e = 0 -> 1 % m; negative a is normalized.
ll rb_pow(ll a, ll e, ll m = MOD) {
    ll r = 1 % m; a %= m; if (a < 0) a += m;
    for (; e > 0; e >>= 1, a = a * a % m) if (e & 1) r = r * a % m;
    return r;
}

// rb_egcd + rb_inv: inverse for ANY modulus | O(log m) | rb_inv(3, 7) == 5
// Returns -1 if gcd(a, m) != 1 (no inverse exists).
ll rb_egcd(ll a, ll b, ll& x, ll& y) {
    if (!b) { x = 1; y = 0; return a; }
    ll x1, y1, g = rb_egcd(b, a % b, x1, y1);
    x = y1; y = x1 - (a / b) * y1; return g;
}
ll rb_inv(ll a, ll m = MOD) {
    ll x, y, g = rb_egcd(((a % m) + m) % m, m, x, y);
    return g == 1 ? (x % m + m) % m : -1;
}

// rb_gcd / rb_lcm | O(log) | rb_lcm(4, 6) == 12.  lcm(0, x) = 0 (avoids divide-by-zero).
ll rb_gcd(ll a, ll b) { return std::gcd(a, b); }
ll rb_lcm(ll a, ll b) { return (a == 0 || b == 0) ? 0 : a / std::gcd(a, b) * b; }  // result may exceed ll

// rb_Comb: factorials + nCr | build O(n), query O(1) | rb_Comb cb(2e5 + 5); cb.C(5, 2) == 10
// REQUIRES prime modulus and n < modulus. C(n, k) = 0 if k < 0 or k > n.
struct rb_Comb {
    vll f, inv_f; ll m;
    rb_Comb(int n, ll m_ = MOD) : f(n + 1), inv_f(n + 1), m(m_) {
        f[0] = 1;
        for (int i = 1; i <= n; i++) f[i] = f[i - 1] * i % m;
        inv_f[n] = rb_pow(f[n], m - 2, m);
        for (int i = n; i > 0; i--) inv_f[i - 1] = inv_f[i] * i % m;
    }
    ll C(int n, int k) const {
        if (n < 0 || k < 0 || k > n) return 0;
        return f[n] * inv_f[k] % m * inv_f[n - k] % m;
    }
};

// rb_sieve: linear sieve, fills rb_spf (smallest prime factor) and rb_primes | O(n)
// rb_sieve(1e6); rb_spf[x] is the smallest prime factor of x (0 for x < 2).
vi rb_spf, rb_primes;
void rb_sieve(int n) {
    rb_spf.assign(n + 1, 0); rb_primes.clear();
    for (int i = 2; i <= n; i++) {
        if (!rb_spf[i]) { rb_spf[i] = i; rb_primes.push_back(i); }
        for (int p : rb_primes) {
            if (p > rb_spf[i] || (ll)i * p > n) break;
            rb_spf[i * p] = p;
        }
    }
}

// rb_factor_spf: factorize x <= sieve limit | O(log x) | needs rb_sieve first. Returns {prime, exponent}.
// Edge: x = 1 -> empty vector.
vector<pii> rb_factor_spf(int x) {
    vector<pii> f;
    while (x > 1) { int p = rb_spf[x], c = 0; while (x % p == 0) x /= p, c++; f.push_back({p, c}); }
    return f;
}

// rb_factor: trial-division factorization, no sieve | O(sqrt x) | fine for x <= ~1e12
vector<pair<ll, int>> rb_factor(ll x) {
    vector<pair<ll, int>> f;
    for (ll p = 2; p * p <= x; p++)
        if (x % p == 0) { int c = 0; while (x % p == 0) x /= p, c++; f.push_back({p, c}); }
    if (x > 1) f.push_back({x, 1});
    return f;
}

// rb_Mint: modular integer using global MOD (must be prime for '/') | each op O(1), '/' O(log MOD)
// rb_Mint a = 5, b = 7; cout << a * b / a;   // 7
struct rb_Mint {
    ll v;
    rb_Mint(ll x = 0) { v = x % MOD; if (v < 0) v += MOD; }
    rb_Mint& operator+=(const rb_Mint& o) { v += o.v; if (v >= MOD) v -= MOD; return *this; }
    rb_Mint& operator-=(const rb_Mint& o) { v -= o.v; if (v < 0) v += MOD; return *this; }
    rb_Mint& operator*=(const rb_Mint& o) { v = v * o.v % MOD; return *this; }
    rb_Mint pow(ll e) const { rb_Mint r(1), b = *this; for (; e > 0; e >>= 1, b *= b) if (e & 1) r *= b; return r; }
    rb_Mint inv() const { return pow(MOD - 2); }  // undefined if v == 0
    rb_Mint& operator/=(const rb_Mint& o) { return *this *= o.inv(); }
    friend rb_Mint operator+(rb_Mint a, const rb_Mint& b) { return a += b; }
    friend rb_Mint operator-(rb_Mint a, const rb_Mint& b) { return a -= b; }
    friend rb_Mint operator*(rb_Mint a, const rb_Mint& b) { return a *= b; }
    friend rb_Mint operator/(rb_Mint a, const rb_Mint& b) { return a /= b; }
    friend ostream& operator<<(ostream& o, const rb_Mint& a) { return o << a.v; }
    friend istream& operator>>(istream& i, rb_Mint& a) { ll x; i >> x; a = rb_Mint(x); return i; }
};
