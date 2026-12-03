// rb_dp.cpp (tree DP needs rb_dfs_iter from rb_graph.cpp)
// 0/1 knapsack: max value with total weight <= W | O(n W) time, O(W) memory | rb_knap01(w, v, W)
// Loop capacity DOWNWARD so each item is used once. Items with w[i] > W are skipped automatically.
ll rb_knap01(const vi& w, const vll& v, int W) {
    vll dp(W + 1, 0);
    for (size_t i = 0; i < w.size(); i++) for (int c = W; c >= w[i]; c--) dp[c] = max(dp[c], dp[c - w[i]] + v[i]);
    return dp[W];
}
// Unbounded knapsack: same, but loop capacity UPWARD (each item reusable). Requires w[i] > 0 or the answer is unbounded.
ll rb_knap_unbounded(const vi& w, const vll& v, int W) {
    vll dp(W + 1, 0);
    for (size_t i = 0; i < w.size(); i++) for (int c = w[i]; c <= W; c++) dp[c] = max(dp[c], dp[c - w[i]] + v[i]);
    return dp[W];
}

// LIS length, strictly increasing | O(n log n) | for non-decreasing, change lower_bound to upper_bound.
int rb_lis(const vi& a) {
    vi t;
    for (int x : a) { auto it = lower_bound(all(t), x); if (it == t.end()) t.push_back(x); else *it = x; }
    return t.size();
}

// LCS length of two strings | O(nm) time and memory | rb_lcs("abcde", "ace") == 3
int rb_lcs(const string& a, const string& b) {
    int n = a.size(), m = b.size(); vector<vi> dp(n + 1, vi(m + 1, 0));
    for (int i = 1; i <= n; i++) for (int j = 1; j <= m; j++)
        dp[i][j] = a[i - 1] == b[j - 1] ? dp[i - 1][j - 1] + 1 : max(dp[i - 1][j], dp[i][j - 1]);
    return dp[n][m];
}

// Bitmask DP: min-cost assignment of n people to n jobs (n <= ~20) | O(2^n n)
// dp[mask] = min cost when the first popcount(mask) people took exactly the jobs in mask. c[i][j] = cost of person i doing job j.
// TSP variant: dp[mask][last] with dp[1][0] = 0, transition to unvisited nodes. Same idea, O(2^n n^2).
ll rb_assign_bitmask(const vector<vll>& c) {
    int n = c.size(); vll dp(1 << n, INF); dp[0] = 0;
    for (int m = 0; m < (1 << n); m++) {
        if (dp[m] >= INF) continue;
        int i = __builtin_popcount(m); if (i >= n) continue;
        for (int j = 0; j < n; j++) if (!((m >> j) & 1)) dp[m | (1 << j)] = min(dp[m | (1 << j)], dp[m] + c[i][j]);
    }
    return dp[(1 << n) - 1];
}

// Digit DP skeleton: count x in [0, N] whose digit sum == S | O(len * S * 10)
// State: (position, sum so far, tight). For "no leading zeros" problems, add a 'started' flag.
ll rb_digit_sum_count(ll N, int S) {
    if (N < 0 || S < 0) return 0;
    string d = to_string(N); int n = d.size();
    if (S > 9 * n) return 0;
    vector<vector<array<ll, 2>>> memo(n + 1, vector<array<ll, 2>>(S + 1, array<ll, 2>{-1, -1}));
    auto dfs = [&](auto&& self, int pos, int sum, int tight) -> ll {
        if (sum > S) return 0;
        if (pos == n) return sum == S;
        ll& r = memo[pos][sum][tight];
        if (r != -1) return r;
        r = 0; int lim = tight ? d[pos] - '0' : 9;
        for (int x = 0; x <= lim; x++) r += self(self, pos + 1, sum + x, tight && x == lim);
        return r;
    };
    return dfs(dfs, 0, 0, 1);
}

// DP on trees (iterative): max-weight independent set | O(n) | rb_tree_mis(g, w, 0)
// take[u] = best in subtree of u if u chosen; skip[u] = best if u not chosen.
ll rb_tree_mis(const vector<vi>& g, const vll& w, int root = 0) {
    int n = g.size(); vi par; auto order = rb_dfs_iter(g, root, par);
    vll take = w, skip(n, 0);
    for (int i = n - 1; i >= 0; i--) {
        int u = order[i], p = par[u]; if (p < 0) continue;
        take[p] += skip[u]; skip[p] += max(take[u], skip[u]);
    }
    return max(take[root], skip[root]);
}
