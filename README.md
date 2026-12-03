# C++ competitive programming template

Copy `rb_core.cpp` to `sol.cpp`, implement `solve()`, and paste the helpers you need above it. The starter reads a test count. For a single case, set `tc = 1` without reading it from input.

```sh
g++ -std=gnu++17 -O2 -Wall -Wextra sol.cpp -o sol
```

| File | Contents |
| --- | --- |
| `rb_math.cpp` | Modular arithmetic, combinations, sieving and factorization |
| `rb_ds.cpp` | Disjoint sets, range queries, monotonic stacks and prefix sums |
| `rb_graph.cpp` | Traversals, shortest paths, trees and minimum spanning trees |
| `rb_string.cpp` | Prefix and Z functions, substring hashes and palindromes |
| `rb_algo.cpp` | Binary search, windows, compression, bit operations and subset sums |
| `rb_dp.cpp` | Knapsack, subsequences, assignment, digit DP and tree DP |

All snippets use aliases from the core. Include `rb_DSU` for undirected cycle detection and Kruskal, and `rb_dfs_iter` for tree DP. Compile only the assembled `sol.cpp`. The rolling hash uses GCC's unsigned 128-bit extension.

See the [contest guide](CONTEST_GUIDE.md) for indexing conventions, stress testing, VS Code setup and the practice roadmap.
