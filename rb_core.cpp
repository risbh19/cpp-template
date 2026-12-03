// GNU C++17 competitive programming template
#include <bits/stdc++.h>
using namespace std;
using ll = long long; using ull = unsigned long long;
using pii = pair<int, int>; using pll = pair<ll, ll>;
using vi = vector<int>; using vll = vector<ll>;
#define all(x) (x).begin(), (x).end()
#define sz(x) ((int)(x).size())
#define rep(i, a, b) for (int i = (a); i < (b); i++)

const ll MOD = 1'000'000'007LL;  // switch to 998244353 when the statement says so
const ll INF = 4'000'000'000'000'000'000LL;  // Keep finite path costs below this sentinel.
const int IINF = 1'000'000'000;  // 2 * IINF still fits in int

#ifdef LOCAL  // only active with -DLOCAL; on Codeforces this vanishes
template<class A, class B> ostream& operator<<(ostream& o, const pair<A, B>& p);
template<class T, class = decltype(declval<T>().begin()), class = enable_if_t<!is_same_v<T, string>>>
ostream& operator<<(ostream& o, const T& c) {
    o << '{'; bool f = 0;
    for (auto& e : c) { if (f) o << ", "; f = 1; o << e; }
    return o << '}';
}
template<class A, class B> ostream& operator<<(ostream& o, const pair<A, B>& p) {
    return o << '(' << p.first << ", " << p.second << ')';
}
#define dbg(x) (cerr << "[" #x "] = " << (x) << endl)  // one expression per dbg, no commas
#else
#define dbg(x) ((void)0)
#endif

// Anti-hack hash. Use: unordered_map<ll,int,rb_hash> mp; mp.reserve(1 << 18);
struct rb_hash {
    static inline const ull R = chrono::steady_clock::now().time_since_epoch().count();
    static ull mix(ull x) {  // splitmix64 finalizer
        x += 0x9e3779b97f4a7c15ULL;
        x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9ULL;
        x = (x ^ (x >> 27)) * 0x94d049bb133111ebULL;
        return x ^ (x >> 31);
    }
    size_t operator()(ull x) const { return mix(x + R); }
    template<class A, class B> size_t operator()(const pair<A, B>& p) const {
        return mix(mix((ull)p.first + R) ^ (ull)p.second);
    }
};

void solve() {
    // Read one test case and write its answer here.
}
int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);
    // For decimal answers, choose the precision required by the statement:
    // cout << fixed << setprecision(10);
    // Use '\n' for line breaks. Flush explicitly for interactive problems.
    int tc = 1;
    if (!(cin >> tc)) return 0;  // Remove this read for single-case problems.
    while (tc--) {
        solve();
    }
    return 0;
}
