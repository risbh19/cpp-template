## Part 1: Core template

[rb_core.cpp](rb_core.cpp)

**Edge cases checked / warnings**

- `rb_hash`: the random seed changes per run, so a fixed anti-hash test can't target it. It only accepts integer or pair-of-integer keys. For strings, use `map<string,...>`.
- `dbg` prints to `cerr` only, so it never pollutes stdout. With `-DLOCAL` it handles vectors, sets, maps, pairs and nested combinations.
- `'\n'` is used everywhere instead of `endl`. Use `endl` only for interactive problems.

**When to use / not use**

- Use: paste on every problem. Keep `tc` handling consistent with the statement.
- Don't use: `unordered_map` when `map` or sort+binary search fits. n ≤ 2·10⁵ tolerates the extra log factor.
- Watch out: `INF = 4e18` is safe for `min`/comparisons. Dijkstra only adds to finite distances, so it is safe there.

---

## Part 2: Library (paste only what you need)

Files depend on `rb_core.cpp`. Other dependencies are noted at the top of each file.

### 2.1 Math / Number theory

[rb_math.cpp](rb_math.cpp)

**When to use / not use**

- Use: `rb_pow` for any "answer modulo 1e9+7"; `rb_Comb` for repeated nCr; `rb_sieve` when you factor many numbers ≤ \~10⁷.
- Don't use: `rb_Mint` in the tightest loops. It does a `%` per operation, so raw `ll` is faster. Don't use `rb_Comb` when the modulus is not prime.
- Watch out: a sieve to 10⁷ uses about 40 MB for `rb_spf`. If only primality is needed, a bool sieve is lighter.

### 2.2 Data structures

[rb_ds.cpp](rb_ds.cpp)

**When to use / not use**

- Use: DSU for connectivity and Kruskal. BIT for prefix/range sums with updates and for counting inversions. Sparse table for static range min/max. A monotonic stack when the problem says "nearest greater/smaller".
- Don't use: a segment tree when a prefix sum suffices (no updates), or a lazy tree when a BIT with two arrays or offline processing works. Lazy trees are the most bug-prone structure here.
- Watch out: `rb_Seg` uses half-open `[l, r)`, while `rb_BIT`, `rb_Sparse` and `rb_LazySeg` use inclusive `[l, r]`. Mixing these up is a classic off-by-one.

### 2.3 Graphs

[rb_graph.cpp](rb_graph.cpp)

**When to use / not use**

- Use: BFS for unweighted shortest paths and grids; Dijkstra for non-negative weights; DSU/Kruskal for MST and offline connectivity; LCA for tree distances.
- Don't use: Dijkstra with negative edges (use Bellman-Ford, which is not included). Don't use LCA if you only need a few path queries on a small tree, since a plain walk-up is simpler.
- Watch out: Dijkstra stores `ll` distances. Reading a grid as a graph usually needs index math (`id = r*m + c`), not `rb_read_graph`.

### 2.4 Strings

[rb_string.cpp](rb_string.cpp)

**When to use / not use**

- Use: KMP/Z for "find or count occurrences, borders, periods"; hashing when you need many substring-equality checks.
- Don't use: hashing when KMP/Z solves it deterministically, or when strings are tiny. Don't use `rb_count_palindromes` if n > 5000.
- Watch out: for KMP matching, the separator can't appear in the data. An ordinary `s.find()` is O(n·m) worst case, so don't rely on it for adversarial tests.

### 2.5 Algorithms and techniques

[rb_algo.cpp](rb_algo.cpp)

**When to use / not use**

- Use: binary search on answer whenever "minimum x such that feasible" is monotone. Two pointers / window when the condition is monotone in the window.
- Don't use: two pointers with negative numbers for "sum ≤ K" (monotonicity breaks). Don't use meet in the middle when n ≤ 20 (plain bitmask is simpler).
- Watch out: infinite-loop binary searches usually come from `mid = (lo+hi)/2` mixed with the wrong update. Stick to the two templates above.

### 2.6 DP

[rb_dp.cpp](rb_dp.cpp)

**When to use / not use**

- Use: knapsack when you see "choose items under a capacity". LIS for "longest increasing subsequence". Bitmask DP when n ≤ 20. Tree DP for "best over a subtree with a choice at each node".
- Don't use: bitmask DP above n ≈ 22. Don't use `rb_lcs` memory-wise for n, m > \~5000. Don't treat the digit-DP skeleton as a template to paste blindly, since the state changes per problem.
- Watch out: in 0/1 knapsack, a forward loop silently turns it into unbounded knapsack, and nothing warns you.

---

## Part 3: Practice and workflow

### 3.1 Stress testing

[gen.cpp](gen.cpp)

[brute.cpp](brute.cpp)

[stress.sh](stress.sh)

[stress.bat](stress.bat)

**When to use / not use**

- Use: whenever your solution gets WA and you can't see why. Write a slow-but-obvious `brute.cpp` and tiny random inputs.
- Don't use: when the brute force is as complex as the solution, or the problem has multiple valid outputs (then you need a checker program, not `diff`).
- Watch out: generate small inputs (n ≤ 8, values ≤ 10). Failures show up on tiny cases far more often than on big ones.

### 3.2 VS Code snippets

Writing JSON by hand breaks on quotes and `$`. This script builds the snippet file from your own template files, so they never drift out of sync. Put it next to the `rb_*.cpp` files.

[make_snippets.py](make_snippets.py)

Run `python make_snippets.py` from the repository root, then copy `cp.code-snippets` into your workspace’s `.vscode` directory.

Type `rbcore` + Tab in a `.cpp` file to expand the template. The library snippets paste a whole file, so delete the parts you don't need.

### 3.3 Local compile flags

```bash
# strict local debugging (Linux/macOS/WSL)
g++ -std=c++17 -O1 -g -DLOCAL -Wall -Wextra -Wshadow -Wfloat-equal \
    -D_GLIBCXX_DEBUG -fsanitize=address,undefined -fno-sanitize-recover=all sol.cpp -o sol

# speed check (closer to the judge; Codeforces uses roughly -O2 -std=c++17)
g++ -std=c++17 -O2 sol.cpp -o sol_fast
```

- `-D_GLIBCXX_DEBUG` catches `vector[]` out of bounds and invalid iterators. `-fsanitize=address,undefined` catches overflows, bad indexing and uninitialized-pointer use.
- **MinGW on Windows usually doesn't support `-fsanitize=address`.** Use WSL for sanitizers, or just keep `-D_GLIBCXX_DEBUG -Wall -Wextra -Wshadow` natively.
- Sanitizer builds are slow. Never use them for timing.

**When to use / not use**

- Use: the sanitizer build after every WA/RE and before submitting anything with arrays or pointers.
- Don't use: the sanitizer or debug build to judge TLE. Use the `-O2` build.
- Watch out: `-DLOCAL` turns on `dbg`. Without it `dbg` compiles to nothing, so submitting with `dbg` calls left in is safe.

### 3.4 Common mistakes checklist

- **Overflow:** multiplying two `int` values into an `ll` needs a cast first: `1LL * a * b`, not `(ll)(a * b)`. Prefix sums and answers up to \~10¹⁸ need `ll`. `1 << k` with k ≥ 31 is UB, so use `1LL << k`.
- **Negative modulo:** `(a - b) % MOD` can be negative in C++. Use `((a - b) % MOD + MOD) % MOD`. The same goes for `a % m` when `a` may be negative.
- **`endl`:** it flushes every call. With 10⁵+ lines of output it can TLE. Use `'\n'`.
- **Array size / indexing:** size `N + 5`, not `N`. Know whether you are 0- or 1-indexed. Global arrays don't reset between test cases, so clear only the first `n + 1` elements per test.
- **Uninitialized vars:** local `int`/`ll`/arrays hold garbage. Initialize `sum`, `ans`, `best`.
- **Wrong INF:** `INF + w` overflows when `INF` is near the type's max. A too-small INF fails on big answers. `memset(a, 0x3f, ...)` gives 1061109567 per int, not "1e9".
- **`unordered_map` hacking:** use `rb_hash`, or `map`.
- **Resetting per test:** `vector<int> a(n)` inside `solve()` is safe. Globals need explicit clearing.
- **Comparator `<=`:** can crash `sort`. Use `<`.
- **Recursion depth:** a DFS on a path of 2·10⁵ nodes can stack overflow. Use `rb_dfs_iter`.
- **Reading input:** mixing `scanf` and `cin` after `sync_with_stdio(false)` breaks. Pick one.
- **Off-by-one in loops / binary search:** write what `[l, r)` and `[l, r]` mean in a comment.
- **Float comparison:** never use `==` on doubles. Compare with an epsilon, or avoid doubles entirely.
- **`size()` is unsigned:** `for (int i = 0; i < v.size() - 1; i++)` explodes on an empty `v`. Use `sz(v)`.

---

## Part 4: Roadmap

Ratings below are approximate and based on typical Codeforces problem ratings. Filter the problemset by tag and rating yourself.

| #  | Topic                                    | Template function                                        | Rating range where it appears |
| -- | ---------------------------------------- | -------------------------------------------------------- | ----------------------------- |
| 1  | Implementation, math basics, greedy      | core only                                                | 800–1300                      |
| 2  | Sorting, custom comparators, prefix sums | `rb_prefix`, `rb_Pref2D`, `rb_Diff`, comparators         | 800–1400                      |
| 3  | Binary search (incl. on answer)          | `rb_bs_first_true`, `rb_bs_last_true`                    | 1100–1600                     |
| 4  | Two pointers / sliding window            | `rb_count_sub_leq`, `rb_window_max`                      | 1100–1500                     |
| 5  | Number theory basics                     | `rb_gcd/lcm`, `rb_pow`, `rb_sieve`, `rb_factor`          | 1000–1600                     |
| 6  | Modular combinatorics                    | `rb_Comb`, `rb_Mint`, `rb_inv`                           | 1300–1700                     |
| 7  | BFS / DFS / components / grids           | `rb_bfs`, `rb_dfs_iter`, `rb_components`, `rb_bipartite` | 1200–1600                     |
| 8  | DSU                                      | `rb_DSU`, `rb_kruskal`                                   | 1300–1700                     |
| 9  | DP basics (1D/2D, knapsack, LIS, LCS)    | `rb_knap01`, `rb_lis`, `rb_lcs`                          | 1200–1700                     |
| 10 | Shortest paths                           | `rb_dijkstra`, `rb_bfs01`                                | 1500–1900                     |
| 11 | Trees and LCA                            | `rb_Tree`, `rb_LCA`, `rb_tree_mis`                       | 1500–1900                     |
| 12 | Strings (KMP, Z, hashing)                | `rb_prefix_function`, `rb_z`, `rb_Hash`                  | 1400–1900                     |
| 13 | BIT / segment tree / sparse table        | `rb_BIT`, `rb_Seg`, `rb_Sparse`                          | 1500–2000                     |
| 14 | Bitmask DP / meet in the middle          | `rb_assign_bitmask`, `rb_mitm_count_eq`                  | 1600–2000                     |
| 15 | Digit DP, lazy segment tree              | `rb_digit_sum_count`, `rb_LazySeg`                       | 1900+ (beyond Specialist)     |

**Practice sets (5 problems per topic; pick any matching problem from the problemset):**

1. **Implementation / greedy:** 2 at 800–900, 2 at 1000–1100, 1 at 1200–1300. Mix of constructive and "simulate the process".
2. **Sorting / prefix sums:** 2 at 900–1100, 2 at 1200–1300, 1 at 1400 (range-sum queries, "sort then sweep").
3. **Binary search:** 1 at 1100 (plain search), 2 at 1300–1400 (on answer), 2 at 1500–1600 (on answer with a greedy check).
4. **Two pointers:** 2 at 1100–1200, 2 at 1300–1400, 1 at 1500 (subarray/segment counting).
5. **Number theory:** 2 at 1000–1200 (gcd/divisors), 2 at 1300–1500 (modular pow, sieve), 1 at 1600 (factorization-based).
6. **Combinatorics:** 2 at 1300–1500, 3 at 1500–1700 (counting with nCr mod p).
7. **Graph traversal:** 2 at 1200–1300 (grid BFS), 2 at 1400–1500 (components, cycle, bipartite), 1 at 1600.
8. **DSU:** 2 at 1300–1500, 2 at 1500–1600 (offline connectivity), 1 at 1700 (Kruskal).
9. **DP basics:** 2 at 1200–1300, 2 at 1400–1500, 1 at 1600–1700.
10. **Shortest paths:** 2 at 1500–1600 (Dijkstra), 2 at 1700–1800, 1 at 1600 (0-1 BFS or grid with costs).
11. **Trees / LCA:** 2 at 1500–1600 (depth/subtree size), 2 at 1700–1800 (tree DP), 1 at 1800–1900 (LCA).
12. **Strings:** 2 at 1400–1500 (prefix function/Z), 2 at 1600–1700 (hashing), 1 at 1700–1900.
13. **BIT / segment tree:** 2 at 1500–1600 (BIT/inversions), 2 at 1700–1800 (point update/range query), 1 at 1800–2000 (sparse table or lazy).
14. **Bitmask DP / MITM:** 2 at 1600–1700 (subset DP), 2 at 1800–1900, 1 at 2000 (meet in the middle).
15. **Digit DP / lazy tree (stretch):** 5 problems at 1900–2200. Skip these until the rest feels automatic.

**Suggested order:** 1 → 2 → 3 → 4 → 5 → 7 → 9 → 8 → 6 → 10 → 11 → 12 → 13 → 14 → 15. Most Specialist rounds are decided by topics 1–9. Topics 10–15 are the "a bit beyond" tier, so don't stall on them early.

**When to use / not use**

- Use: pick the topic one row below your comfortable rating. Solve its 5 problems *without* the library first, then rewrite them using it.
- Don't use: the table as a strict gate. If you're stuck on a topic for a week, move on and return later.
- Watch out: solving problems above your rating teaches more than repeating easy ones, but only if you read the editorial after a real attempt.

---

## Understanding checklist (don't just paste)

Tick each only when you can do it *from scratch, without looking*:

**Core**

- [ ] Explain why `'\n'` beats `endl`, and what `sync_with_stdio(false)` / `cin.tie(nullptr)` do.
- [ ] Explain how to keep finite arithmetic within the signed 64-bit range.
- [ ] Explain why a plain `unordered_map<int,int>` can be hacked and what `rb_hash` changes.

**Math**

- [ ] Trace `rb_pow(3, 13, 1000)` by hand using the binary of 13.
- [ ] Say when Fermat inverse (`rb_pow(a, m-2)`) is valid and when you need `rb_inv`.
- [ ] Explain why `inv_f` is built backwards from `inv_f[n]`.
- [ ] Explain why the linear sieve visits each composite exactly once.

**Data structures**

- [ ] Explain what `i & -i` does and why `add` goes *up* while `pre` goes *down*.
- [ ] Explain why `find` with path halving plus union by size is nearly O(1).
- [ ] Say why `rb_Sparse` fails for sums and which operations it supports.
- [ ] Explain how `rb_Seg` is laid out (leaves at `n..2n-1`) and why `query` is half-open.
- [ ] Trace `push` in `rb_LazySeg` and say why it's needed before recursing.
- [ ] Say why the monotonic stack is O(n) even with a `while` inside a `for`.

**Graphs**

- [ ] Explain why Dijkstra needs `if (du > d[u]) continue;` and why it fails with negative edges.
- [ ] Explain why 0-1 BFS pushes weight-0 edges to the *front* of the deque.
- [ ] Say how `rb_toposort` detects a cycle and what the leftover nodes mean.
- [ ] Walk through `rb_dfs_iter` with `it[u]` as an edge pointer, and explain why it's a true DFS.
- [ ] Explain binary lifting: why `up[k][v] = up[k-1][up[k-1][v]]`, and the two steps of `lca` (equalize depth, then jump together).
- [ ] Explain why Kruskal sorts edges and what DSU is protecting against.

**Strings**

- [ ] Explain what `pi[i]` means and why the `while` loop falls back through `pi[j-1]`.
- [ ] Explain the Z-box `[l, r)` idea and why `z[i] = min(r - i, z[i - l])` is valid.
- [ ] Explain why the hash uses a random base and mod 2^61-1, and what `get(l, r)` computes.

**Algorithms**

- [ ] Say what must be true about `ok(x)` for binary search on answer, and why `rb_bs_first_true` ends at `lo`.
- [ ] Explain why two pointers needs non-negative values for "sum ≤ K".
- [ ] Explain why a comparator with `<=` can crash `sort`.
- [ ] Say how meet in the middle turns 2⁴⁰ into about 2²⁰ work.

**DP**

- [ ] Explain why 0/1 knapsack loops capacity downward, and what changes if you go upward.
- [ ] Explain why `lower_bound` gives strict LIS and what `upper_bound` would give.
- [ ] Write the LCS recurrence from memory and say which cells each cell depends on.
- [ ] Explain what `dp[mask]` means in `rb_assign_bitmask` and why `popcount(mask)` identifies the person.
- [ ] Explain the three digit-DP state parts and why `tight` exists.
- [ ] Explain why reverse preorder is a valid order for tree DP (children before parents).

**Workflow**

- [ ] Run `stress.sh` or `stress.bat` on a problem you solved and deliberately introduce a bug to see it get caught.
- [ ] Compile with `-fsanitize` and read one sanitizer report end to end.

Before the next contest, paste `rb_core.cpp` into a blank file and solve one 800-rated problem with it, so every piece is familiar. Then add one library file at a time as problems call for it.
