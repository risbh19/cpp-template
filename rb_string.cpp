// rb_string.cpp
// Prefix function (KMP) | O(n) | pi[i] = longest proper border of s[0..i]
// Find pattern p in text t: pi = rb_prefix_function(p + '#' + t); occurrences end where pi == sz(p). '#' must not occur in either string.
vi rb_prefix_function(const string& s) {
    int n = s.size(); vi pi(n, 0);
    for (int i = 1; i < n; i++) {
        int j = pi[i - 1];
        while (j > 0 && s[i] != s[j]) j = pi[j - 1];
        if (s[i] == s[j]) j++;
        pi[i] = j;
    }
    return pi;
}

// Z-function | O(n) | z[i] = LCP of s and s[i..]; z[0] = 0 by convention here.
vi rb_z(const string& s) {
    int n = s.size(); vi z(n, 0);
    for (int i = 1, l = 0, r = 0; i < n; i++) {
        if (i < r) z[i] = min(r - i, z[i - l]);
        while (i + z[i] < n && s[z[i]] == s[i + z[i]]) z[i]++;
        if (i + z[i] > r) { l = i; r = i + z[i]; }
    }
    return z;
}

// rb_Hash: polynomial rolling hash mod 2^61-1 with a random base (anti-hack) | build O(n), get O(1)
// rb_Hash h(s); h.get(l, r) = hash of s[l..r) ; compare two substrings by comparing hashes.
// Collision chance is ~n/2^61 per comparison, negligible but not zero.
struct rb_Hash {
    static const ull M = (1ULL << 61) - 1;
    static ull mul(ull a, ull b) {
        __uint128_t t = (__uint128_t)a * b;
        ull r = (ull)(t & M) + (ull)(t >> 61);
        return r >= M ? r - M : r;
    }
    vector<ull> h, pw;
    rb_Hash(const string& s) {
        static mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());
        static const ull base = 257 + rng() % (M - 258);  // > any char value
        int n = s.size(); h.assign(n + 1, 0); pw.assign(n + 1, 1);
        for (int i = 0; i < n; i++) {
            h[i + 1] = mul(h[i], base) + (unsigned char)s[i]; if (h[i + 1] >= M) h[i + 1] -= M;
            pw[i + 1] = mul(pw[i], base);
        }
    }
    ull get(int l, int r) const { return (h[r] + M - mul(h[l], pw[r - l])) % M; }
};
// All instances share a process-wide base for comparisons across strings.


// Palindromes
bool rb_is_palindrome(const string& s) { int i = 0, j = (int)s.size() - 1; while (i < j) if (s[i++] != s[j--]) return false; return true; }
// Count all palindromic substrings by expanding around centers | O(n^2) | fine for n <= ~5000
ll rb_count_palindromes(const string& s) {
    int n = s.size(); ll c = 0;
    for (int ctr = 0; ctr < 2 * n - 1; ctr++) {
        int l = ctr / 2, r = l + ctr % 2;
        while (l >= 0 && r < n && s[l] == s[r]) { c++; l--; r++; }
    }
    return c;
}
// Manacher (O(n)) is intentionally left out. It rarely matters below ~1700.
