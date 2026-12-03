// rb_math.cpp
// rb_pow: a^e mod m | O(log e) | rb_pow(2, 10, MOD). Needs m <= ~3e9 (a*a must fit in ll), e >= 0.
// Edge: e = 0 -> 1 % m; negative a is normalized.
ll rb_pow(ll a, ll e, ll m = MOD) {
    ll r = 1 % m; a %= m; if (a < 0) a += m;
    for (; e > 0; e >>= 1, a = a * a % m) if (e & 1) r = r * a % m;
    return r;
}
