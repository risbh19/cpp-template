// rb_graph.cpp (depends on rb_core and rb_DSU from rb_ds.cpp)
using rb_Edge = pair<int, ll>;  // (to, weight)
// Read an unweighted graph, 1-indexed input -> 0-indexed adjacency list | O(n + m)
vector<vi> rb_read_graph(int n, int m, bool directed = false) {
    vector<vi> g(n);
    while (m--) { int a, b; cin >> a >> b; --a; --b; g[a].push_back(b); if (!directed) g[b].push_back(a); }
    return g;
}
vector<vector<rb_Edge>> rb_read_wgraph(int n, int m, bool directed = false) {
    vector<vector<rb_Edge>> g(n);
    while (m--) { int a, b; ll w; cin >> a >> b >> w; --a; --b; g[a].push_back({b, w}); if (!directed) g[b].push_back({a, w}); }
    return g;
}

// BFS: shortest distances in an unweighted graph, -1 = unreachable | O(n + m) | vi d = rb_bfs(g, 0);
vi rb_bfs(const vector<vi>& g, int s) {
    vi d(g.size(), -1); queue<int> q; d[s] = 0; q.push(s);
    while (!q.empty()) { int u = q.front(); q.pop(); for (int v : g[u]) if (d[v] < 0) { d[v] = d[u] + 1; q.push(v); } }
    return d;
}

// Iterative DFS (true DFS order, no recursion-depth risk) | O(n + m)
// Returns the preorder; fills par (-1 for the root and for unreachable nodes). vi par; auto ord = rb_dfs_iter(g, 0, par);
vi rb_dfs_iter(const vector<vi>& g, int s, vi& par) {
    int n = g.size(); par.assign(n, -1);
    vector<char> seen(n, 0); vi it(n, 0), order, st{s};
    seen[s] = 1; order.push_back(s);
    while (!st.empty()) {
        int u = st.back();
        if (it[u] < (int)g[u].size()) {
            int v = g[u][it[u]++];
            if (!seen[v]) { seen[v] = 1; par[v] = u; order.push_back(v); st.push_back(v); }
        } else st.pop_back();
    }
    return order;
}
// Recursive DFS is fine up to depth ~1e5 on Codeforces, but chains of 2e5+ can overflow the stack. Prefer rb_dfs_iter.

// Connected components | O(n + m) | vi comp; int c = rb_components(g, comp);  comp[v] in [0, c)
int rb_components(const vector<vi>& g, vi& comp) {
    int n = g.size(), c = 0; comp.assign(n, -1);
    for (int s = 0; s < n; s++) if (comp[s] < 0) {
        queue<int> q; comp[s] = c; q.push(s);
        while (!q.empty()) { int u = q.front(); q.pop(); for (int v : g[u]) if (comp[v] < 0) { comp[v] = c; q.push(v); } }
        c++;
    }
    return c;
}

// Dijkstra: NON-NEGATIVE weights only | O((n + m) log n) | vll d = rb_dijkstra(g, 0); unreachable = INF
vll rb_dijkstra(const vector<vector<rb_Edge>>& g, int s) {
    vll d(g.size(), INF); priority_queue<pll, vector<pll>, greater<pll>> pq;
    d[s] = 0; pq.push({0, s});
    while (!pq.empty()) {
        auto [du, u] = pq.top(); pq.pop();
        if (du > d[u]) continue;  // stale entry
        for (auto [v, w] : g[u]) if (w < d[v] - du) { d[v] = du + w; pq.push({d[v], v}); }
    }
    return d;
}

// 0-1 BFS: edge weights exactly 0 or 1 | O(n + m)
vll rb_bfs01(const vector<vector<rb_Edge>>& g, int s) {
    vll d(g.size(), INF); deque<int> dq; d[s] = 0; dq.push_back(s);
    while (!dq.empty()) {
        int u = dq.front(); dq.pop_front();
        for (auto [v, w] : g[u]) if (d[u] + w < d[v]) {
            d[v] = d[u] + w;
            if (w == 0) dq.push_front(v); else dq.push_back(v);
        }
    }
    return d;
}

// Topological sort (Kahn) | O(n + m) | if sz(order) < n, the directed graph has a cycle.
vi rb_toposort(const vector<vi>& g) {
    int n = g.size(); vi indeg(n, 0), order;
    for (int u = 0; u < n; u++) for (int v : g[u]) indeg[v]++;
    queue<int> q; for (int u = 0; u < n; u++) if (!indeg[u]) q.push(u);
    while (!q.empty()) { int u = q.front(); q.pop(); order.push_back(u); for (int v : g[u]) if (--indeg[v] == 0) q.push(v); }
    return order;
}
bool rb_has_cycle_directed(const vector<vi>& g) { return sz(rb_toposort(g)) < sz(g); }
// Undirected cycle via DSU on an edge list | O(m alpha). Self-loops and duplicate edges count as cycles.
bool rb_has_cycle_undirected(int n, const vector<pii>& edges) {
    rb_DSU d(n); for (auto [a, b] : edges) if (!d.unite(a, b)) return true; return false;
}

// Bipartite check by BFS 2-coloring | O(n + m) | vi col; bool ok = rb_bipartite(g, col);  A self-loop gives false.
bool rb_bipartite(const vector<vi>& g, vi& col) {
    int n = g.size(); col.assign(n, -1);
    for (int s = 0; s < n; s++) if (col[s] < 0) {
        queue<int> q; col[s] = 0; q.push(s);
        while (!q.empty()) {
            int u = q.front(); q.pop();
            for (int v : g[u]) { if (col[v] < 0) { col[v] = col[u] ^ 1; q.push(v); } else if (col[v] == col[u]) return false; }
        }
    }
    return true;
}

// rb_Tree: parent, depth, subtree size from a root (input must be a tree) | O(n) | rb_Tree tr(g, 0); tr.sub[v]
struct rb_Tree {
    int n; vi par, dep, sub, order;
    rb_Tree(const vector<vi>& g, int root = 0) : n(g.size()), dep(n, 0), sub(n, 1) {
        order = rb_dfs_iter(g, root, par);
        for (int u : order) if (par[u] >= 0) dep[u] = dep[par[u]] + 1;
        for (int i = n - 1; i > 0; i--) sub[par[order[i]]] += sub[order[i]];  // reverse preorder: children first
    }
};

// rb_LCA: binary lifting | build O(n log n), query O(log n) | rb_LCA lca(g, 0); lca.lca(a, b); lca.dist(a, b); lca.kth(v, k)
// kth(v, k) = k-th ancestor (stays at the root if k > depth). Edge: lca(v, v) = v.
struct rb_LCA {
    int n, LOG; vector<vi> up; vi dep;
    rb_LCA(const vector<vi>& g, int root = 0) : n(g.size()) {
        LOG = 1; while ((1 << LOG) < n) LOG++;
        up.assign(LOG, vi(n, root)); dep.assign(n, 0);
        vi par; auto order = rb_dfs_iter(g, root, par);
        for (int u : order) if (par[u] >= 0) { up[0][u] = par[u]; dep[u] = dep[par[u]] + 1; }
        for (int k = 1; k < LOG; k++) for (int v = 0; v < n; v++) up[k][v] = up[k - 1][up[k - 1][v]];
    }
    int kth(int v, int k) const { k = min(k, dep[v]); for (int b = 0; b < LOG; b++) if (k >> b & 1) v = up[b][v]; return v; }
    int lca(int a, int b) const {
        if (dep[a] < dep[b]) swap(a, b);
        a = kth(a, dep[a] - dep[b]);
        if (a == b) return a;
        for (int k = LOG - 1; k >= 0; k--) if (up[k][a] != up[k][b]) { a = up[k][a]; b = up[k][b]; }
        return up[0][a];
    }
    int dist(int a, int b) const { return dep[a] + dep[b] - 2 * dep[lca(a, b)]; }
};

// Kruskal MST | O(m log m) | returns total weight, or -1 if the graph is disconnected. Needs n >= 1.
// vector<rb_WEdge> e; ll w = rb_kruskal(n, e);   (pass &used to also get the chosen edges)
struct rb_WEdge { ll w; int u, v; };
ll rb_kruskal(int n, vector<rb_WEdge> e, vector<rb_WEdge>* used = nullptr) {
    sort(all(e), [](const rb_WEdge& a, const rb_WEdge& b) { return a.w < b.w; });
    rb_DSU d(n); ll tot = 0; int cnt = 0;
    for (auto& x : e) if (d.unite(x.u, x.v)) { tot += x.w; cnt++; if (used) used->push_back(x); }
    return cnt == n - 1 ? tot : -1;
}
