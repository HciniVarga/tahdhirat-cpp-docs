# C++ Competitive Programming — Complete Reference
## CodeQuest 4.0 (INSAT) — Codeforces Style, Ratings 1000–2200

**Author:** Mohamed Dhia Hsini — INSAT GL2
**Goal:** Copy-paste straight into your contest `.cpp` file. No writing from scratch.
**Language:** French/English mixed

---

## How to use this document

Each section explains a topic, then gives **copy-paste-ready C++ code** you can drop directly into your Codeforces/CodeQuest solution file. Everything is general — works for any problem of that type, not one specific example.

### The master boilerplate (copy this first)

```cpp
#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ull = unsigned long long;
using ld = long double;
using vi = vector<int>;
using vll = vector<ll>;
using vvi = vector<vector<int>>;
using vvll = vector<vector<ll>>;
using pii = pair<int,int>;
using pll = pair<ll,ll>;
using vpii = vector<pii>;
using vpll = vector<pll>;

#define FAST_IO() do { ios::sync_with_stdio(false); cin.tie(nullptr); } while(0)
#define ALL(x) (x).begin(), (x).end()
#define SZ(x) ((int)(x).size())

const int INF = 1e9 + 7;
const ll  INFLL = 1e18 + 7;
const int MOD = 1e9 + 7;
const int MOD2 = 998244353;
const double EPS = 1e-9;

void solve(){
    // your code here
}

int main(){
    FAST_IO();
    int t = 1;
    // cin >> t;   // multiple test cases
    while(t--) solve();
    return 0;
}
```

**Rules that win contests:**
1. Always call `FAST_IO()` at the start of `main()` — otherwise you TLE on big I/O.
2. Use `'\n'` not `endl` (endl flushes, slow).
3. Use `0LL` not `0` in `accumulate` to avoid overflow.
4. Indices: pick 0-based or 1-based and stay consistent.
5. `lower_bound`/`upper_bound`/`binary_search` need a **sorted** range.

---

## Table of contents

1. [Boilerplate & Basics](#boilerplate)
2. [Fast I/O](#io)
3. [Vector (complete)](#vector)
4. [String (complete)](#string)
5. [Map & Set (ordered + hash)](#map-set)
6. [Algorithms: sort, search, count, transform](#algorithms)
7. [Math & Number Theory (pgcd, primes, mod, combinatorics)](#math)
8. [Containers: stack, queue, deque, priority_queue, pair, tuple](#containers)
9. [Advanced DS: Fenwick, Segment Tree, DSU, Sparse Table](#adv-ds)
10. [Graphs: BFS, DFS, Dijkstra, Floyd, Topo, MST](#graphs)
11. [Dynamic Programming patterns](#dp)
12. [Greedy, Two Pointers, Sliding Window, Prefix/Suffix sums](#greedy)
13. [Binary Search (value + on answer)](#binsearch)
14. [Recursion & Backtracking](#recursion)
15. [Bit Manipulation](#bits)
16. [String Algorithms: KMP, Z, Hashing](#strings-adv)
17. [Geometry basics](#geometry)
18. [Common Codeforces Patterns (1000-2200)](#patterns)
19. [Master Copy-Paste Snippets](#master-snippets)

---
