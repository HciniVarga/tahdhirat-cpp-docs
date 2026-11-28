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

[pagebreak]

# 1. Boilerplate & Basics

## 1.1 Headers & namespaces

```cpp
#include <bits/stdc++.h>   // every standard header at once (Codeforces standard)
using namespace std;       // avoid std:: prefix
```

| Header | What it gives you |
|--------|-------------------|
| `<iostream>` | cin/cout |
| `<vector>` | vector |
| `<string>` | string |
| `<map>`, `<unordered_map>` | map, unordered_map |
| `<set>`, `<unordered_set>` | set, unordered_set |
| `<algorithm>` | sort, reverse, min, max, lower_bound, find, count, accumulate... |
| `<numeric>` | accumulate, gcd, lcm (C++17) |
| `<queue>`, `<stack>`, `<deque>` | queue, stack, deque, priority_queue |
| `<utility>` | pair |
| `<tuple>` | tuple |
| `<cmath>` | abs, sqrt, pow, ceil, floor |
| `<bitset>` | bitset |

## 1.2 Type aliases (copy-paste)

```cpp
using ll  = long long;
using ull = unsigned long long;
using ld  = long double;
using vi  = vector<int>;
using vll = vector<long long>;
using vvi = vector<vector<int>>;
using vd  = vector<double>;
using pii = pair<int,int>;
using pll = pair<ll,ll>;
using vpii = vector<pair<int,int>>;
using vpll = vector<pair<ll,ll>>;
using si = set<int>;
using usi = unordered_set<int>;
using mii = map<int,int>;
using umii = unordered_map<int,int>;
using msi = map<string,int>;
```

## 1.3 Constants

```cpp
const int INF   = 1e9 + 7;
const ll  INFLL = 1e18 + 7;
const int MOD   = 1e9 + 7;
const int MOD2  = 998244353;
const double EPS = 1e-9;
```

## 1.4 Macros (optional, copy if you like them)

```cpp
#define FAST_IO() do { ios::sync_with_stdio(false); cin.tie(nullptr); } while(0)
#define ALL(x) (x).begin(), (x).end()
#define SZ(x) ((int)(x).size())
#define REP(i, n) for(int i = 0; i < (n); i++)
#define FOR(i, a, b) for(int i = (a); i < (b); i++)
```

## 1.5 Minimal working program

```cpp
#include <bits/stdc++.h>
using namespace std;
#define FAST_IO() do { ios::sync_with_stdio(false); cin.tie(nullptr); } while(0)

void solve(){
    int n;
    cin >> n;
    cout << n * 2 << '\n';
}

int main(){
    FAST_IO();
    int t = 1;
    cin >> t;
    while(t--) solve();
    return 0;
}
```

**Key point:** Read `t` test cases, call `solve()` for each. This is the Codeforces standard structure.

---

[pagebreak]

# 2. Vector (complete reference)

Vector = dynamic array. Most-used container in CP.

## 2.1 Creation

```cpp
vi v;                              // empty
vi v2(5);                          // 5 zeros
vi v3(5, 7);                       // 5 elements all = 7
vi v4 = {1, 2, 3, 4, 5};           // initializer list
vi v5(v3);                         // copy
vi v6(begin(v3), end(v3));         // range copy
vi v7(10, -1);                     // 10 elements all -1 (great for grids)
```

## 2.2 Access (O(1))

```cpp
int n = (int)v.size();             // cast to int to avoid sign warnings
bool empty = v.empty();
int x = v[i];                      // i-th element, NO bounds check (fastest)
int x2 = v.at(i);                  // WITH bounds check (throws if bad)
int first = v.front();             // v[0]
int last  = v.back();              // v[size-1]
int* p = v.data();                 // raw pointer
```

## 2.3 Modification

```cpp
v.push_back(x);                    // add at end (amortized O(1))
v.pop_back();                      // remove last
v.insert(v.begin() + pos, x);      // insert at index pos (O(n))
v.insert(v.begin() + pos, {1,2,3});// insert multiple
v.erase(v.begin() + pos);          // erase at index pos (O(n))
v.erase(v.begin()+lo, v.begin()+hi); // erase range [lo,hi)
v.clear();                         // remove all
v.resize(n);                       // size n (add 0s or truncate)
v.resize(n, val);                  // size n, new = val
v.assign(10, 5);                   // replace: 10 elements all = 5
v.swap(v2);                        // swap contents (O(1))
```

## 2.4 Capacity

```cpp
v.capacity();                      // allocated space (>= size)
v.reserve(100);                    // pre-allocate (avoids reallocations — big speed win)
v.shrink_to_fit();                 // capacity = size
```

## 2.5 2D vector (grid / matrix)

```cpp
int n = 3, m = 4;
vvi grid(n, vi(m));                // n x m, all 0
vvi grid2(n, vi(m, -1));           // all -1
grid[i][j];                        // cell (i, j)
// flatten for speed: vi flat(n * m); access flat[i * m + j];
```

## 2.6 Algorithms on vector (need <algorithm>)

```cpp
sort(v.begin(), v.end());                          // ascending
sort(v.begin(), v.end(), greater<int>());          // descending
sort(v.begin(), v.end(), [](int a, int b){ return a > b; }); // custom
reverse(v.begin(), v.end());                       // reverse order
int mn = *min_element(v.begin(), v.end());         // min value
int mx = *max_element(v.begin(), v.end());         // max value
ll sum = accumulate(v.begin(), v.end(), 0LL);      // SUM — ALWAYS 0LL!
int c  = count(v.begin(), v.end(), x);             // occurrences of x
auto it = find(v.begin(), v.end(), x);             // first x or end()
transform(v.begin(), v.end(), v.begin(), [](int x){ return x*2; }); // x2 each
fill(v.begin(), v.end(), val);                     // all = val
generate(v.begin(), v.end(), rng);                 // fill via generator
```

## 2.7 Binary search (vector MUST be sorted first)

```cpp
sort(v.begin(), v.end());
bool found = binary_search(v.begin(), v.end(), x);     // x present?
auto lb = lower_bound(v.begin(), v.end(), x);          // first >= x
auto ub = upper_bound(v.begin(), v.end(), x);          // first > x
int idx   = (int)(lb - v.begin());                     // index
int count_eq = (int)(ub - lb);                         // elements == x
```

## 2.8 Remove duplicates (sorted only)

```cpp
sort(v.begin(), v.end());
v.erase(unique(v.begin(), v.end()), v.end());   // true dedup
```

## 2.9 Example: read n ints into vector

```cpp
int n;
cin >> n;
vi a(n);
for(int i = 0; i < n; i++) cin >> a[i];
// or:
vi a;
int x;
while(cin >> x) a.push_back(x);   // read until EOF
```

---

[pagebreak]

# 3. String (complete reference)

## 3.1 Creation

```cpp
string s;                                // empty
string s2 = "hello";                     // literal
string s3(5, 'a');                       // "aaaaa"
string s4(s2);                           // copy
string s5 = s2.substr(1, 3);             // "ell" (pos, len)
string s6 = s2 + " world";               // concat
```

## 3.2 Access & modification

```cpp
int n = (int)s.size();                   // == s.length()
bool empty = s.empty();
char c = s[i];                           // i-th char (no bounds check)
char c2 = s.at(i);                       // bounds check
char first = s.front(), last = s.back();
s.push_back('x');                        // append char
s.pop_back();                            // remove last char
s += "more";                             // append string
s.append(3, '!');                        // append "!!!"
s.insert(pos, "abc");                    // insert at index pos
s.erase(pos, len);                       // erase len chars from pos
s.erase(pos);                            // erase from pos to end
s.clear();                               // empty
s.resize(n);                             // length n
s.resize(n, 'x');                        // new chars = 'x'
s.replace(pos, len, "replacement");      // replace [pos, pos+len)
```

## 3.3 Search

```cpp
size_t pos = s.find("sub");              // index of first "sub", or string::npos
bool found = (s.find("sub") != string::npos);
size_t pos2 = s.find("sub", start);      // search from index start
size_t rpos = s.rfind("sub");            // last occurrence
size_t fpos = s.find_first_of("aeiou");  // first char matching set
size_t lpos = s.find_last_of("aeiou");   // last char matching set
```

## 3.4 Compare

```cpp
bool eq = (s1 == s2);
bool less = (s1 < s2);                   // lexicographic
int cmp = s1.compare(s2);                // <0, ==0, >0
```

## 3.5 Substring

```cpp
string sub = s.substr(pos);              // pos to end
string sub2 = s.substr(pos, len);        // len chars from pos
```

## 3.6 Convert number <-> string

```cpp
int x = stoi("42");                      // string -> int
ll xl = stoll("42");                     // string -> long long
double d = stod("3.14");                 // string -> double
string s2 = to_string(42);               // int -> string
string s3 = to_string(3.14);             // double -> string
int xi = c - '0';                        // char digit -> int
char cc = '0' + xi;                      // int digit -> char
```

## 3.7 Char classification (<cctype>)

```cpp
isdigit(c); isalpha(c); islower(c); isupper(c); isspace(c);
tolower(c); toupper(c);
```

## 3.8 Helpers: trim & split (copy-paste)

```cpp
string trim(const string& s){
    size_t a = s.find_first_not_of(" \t\r\n");
    size_t b = s.find_last_not_of(" \t\r\n");
    if(a == string::npos) return "";
    return s.substr(a, b - a + 1);
}

vector<string> split(const string& s, char delim){
    vector<string> tokens;
    stringstream ss(s);
    string item;
    while(getline(ss, item, delim)) tokens.push_back(item);
    return tokens;
}
```

## 3.9 Reverse a string

```cpp
string t = s;
reverse(t.begin(), t.end());
```

---

[pagebreak]

# 4. Map & Set (ordered + hash)

## 4.1 Map — key -> value

`map` = ordered (red-black tree), O(log n).  `unordered_map` = hash table, O(1) average.

### Creation & insertion

```cpp
map<string,int> m;
m["key"] = value;                        // insert OR overwrite (CREATES if missing!)
m.insert({"key", value});                // insert pair (no overwrite if exists)
m.insert_or_assign("key", value);        // insert or overwrite
m.emplace("key", value);                 // construct in-place

unordered_map<string,int> um;
um["key"] = value;                       // same for hash map
```

### Access (ATTENTION — m[] creates!)

```cpp
int val = m.at("key");                   // value, throws if missing (SAFE — use this)
auto it = m.find("key");                 // iterator, or m.end() if missing
bool exists = (m.find("key") != m.end());
bool exists2 = m.count("key");           // 1 if present, 0 otherwise
int val2 = m["key"];                     // default 0 if missing — CREATES entry (PIEGE!)
```

### Modification / deletion

```cpp
m.erase("key");                          // erase by key (returns 0 or 1)
m.erase(it);                             // erase by iterator
m.clear();                               // remove all
m["key"] = newval;                       // update value
```

### Iteration (map iterates sorted by key)

```cpp
for(auto& [k, v] : m) cout << k << " = " << v << '\n';   // C++17 structured binding
for(auto it = m.begin(); it != m.end(); ++it){ ... }
```

### Ordered-map specific

```cpp
auto it_lo = m.lower_bound("k");         // first key >= "k"
auto it_hi = m.upper_bound("k");         // first key > "k"
auto [fk, fv] = *m.begin();              // smallest key
auto [lk, lv] = *m.rbegin();             // largest key
```

### Example: frequency counting

```cpp
string s = "banana";
map<char,int> f;
for(char c : s) f[c]++;                  // f['a']=3, f['b']=1, f['n']=2
cout << f['a'];                          // 3
```

### Example: coordinate compression

```cpp
vi a = {100, 5, 100, 7, 5};
vi b = a;
sort(b.begin(), b.end());
b.erase(unique(b.begin(), b.end()), b.end());
map<int,int> comp;
for(int i = 0; i < (int)b.size(); i++) comp[b[i]] = i;
for(int x : a) cout << comp[x] << ' ';   // 2 0 2 1 0
```

---

## 4.2 Set — unique elements

`set` = ordered, O(log n). `unordered_set` = hash, O(1) average.
**No `operator[]` or `at()`** — use `find` / `count`.

```cpp
set<int> s;
s.insert(5);                             // ignored if already present
bool present = (s.find(x) != s.end());
bool present2 = s.count(x);              // 1 if present
s.erase(2);                              // erase value x
s.clear();
for(int x : s) cout << x << ' ';         // ascending order
for(auto it = s.rbegin(); it != s.rend(); ++it) cout << *it << ' '; // descending

// ordered-set specific:
auto it_lo = s.lower_bound(x);           // first >= x
auto it_hi = s.upper_bound(x);           // first > x
int smallest = *s.begin();               // minimum
int largest  = *s.rbegin();              // maximum
```

### Example: distinct count

```cpp
vi a = {1, 2, 2, 3, 1, 4};
set<int> s(a.begin(), a.end());
cout << s.size();                        // 4
```

### Example: check duplicates

```cpp
bool hasDuplicates(const vi& a){
    set<int> s(a.begin(), a.end());
    return s.size() != a.size();
}
```

---

## 4.3 Multiset (sorted, allows duplicates)

`multiset` = `set` but allows duplicate values. Keeps elements sorted. O(log n) per op.
**Critical trap:** `ms.erase(x)` erases ALL copies of `x`. To erase ONE copy, use `ms.erase(ms.find(x))`.

### Creation & insertion

```cpp
multiset<int> ms;
ms.insert(5); ms.insert(5); ms.insert(3);   // {3, 5, 5}
ms.count(5);                                // 2 (number of copies of 5)
```

### Access / membership (same as set)

```cpp
bool present = (ms.find(x) != ms.end());    // x present?
int copies = ms.count(x);                   // how many copies of x
auto it_lo = ms.lower_bound(x);             // first element >= x
auto it_hi = ms.upper_bound(x);             // first element > x
int smallest = *ms.begin();                 // minimum
int largest  = *ms.rbegin();                // maximum
for(int x : ms) cout << x << ' ';           // ascending, duplicates included
```

### Deletion (THE TRAP)

```cpp
ms.erase(5);                // erases ALL copies of 5  — usually NOT what you want
auto it = ms.find(5);
if(it != ms.end()) ms.erase(it);   // erases ONE copy of 5  — USE THIS
ms.erase(it_lo, it_hi);            // erases range [it_lo, it_hi)
ms.clear();
```

### Example: sliding window with duplicates

```cpp
// Maintain a sliding window of values, query max/min, handle duplicates
multiset<int> window;
for(int i = 0; i < n; i++){
    window.insert(a[i]);
    if(i >= k) window.erase(window.find(a[i - k]));   // remove ONE outgoing value
    if(i >= k - 1){
        int mx = *window.rbegin();   // window maximum
        int mn = *window.begin();    // window minimum
    }
}
```

### Example: find second greater element

```cpp
multiset<int> ms;
int secondGreater(int x){
    auto it = ms.upper_bound(x);     // first element > x
    if(it == ms.end()) return -1;
    it = ms.upper_bound(*it);        // second element > x
    if(it == ms.end()) return -1;
    return *it;
}
```

### multimap (key -> multiple values)

```cpp
multimap<int,int> mm;
mm.insert({2, 10}); mm.insert({2, 20});   // key 2 maps to both 10 and 20
auto range = mm.equal_range(2);           // {first, one-past-last} for key 2
for(auto it = range.first; it != range.second; ++it)
    cout << it->second << ' ';            // 10 20
```

---

[pagebreak]

# 5. Algorithms: sort, search, count, transform

All need `<algorithm>` (inside `bits/stdc++.h`). Sorting first is required for binary search.

## 5.1 Sorting

```cpp
sort(v.begin(), v.end());                          // ascending O(n log n)
sort(v.begin(), v.end(), greater<int>());          // descending
sort(v.begin(), v.end(), [](int a, int b){         // custom comparator
    return a > b;
});
stable_sort(v.begin(), v.end());                   // keeps relative order of equal elements
partial_sort(v.begin(), v.begin()+k, v.end());     // first k elements sorted
```

### Sort vector of pairs / custom struct

```cpp
vector<pair<int,int>> vp = {{2,5},{1,3},{2,4}};
sort(vp.begin(), vp.end());                        // by first, then second
sort(vp.begin(), vp.end(), [](const pii& x, const pii& y){
    return x.second < y.second;                    // by second only
});

// struct with custom sort
struct Item { int w, v; };
vector<Item> items;
sort(items.begin(), items.end(), [](const Item& a, const Item& b){
    return a.w < b.w;                              // sort by weight
});
```

## 5.2 Min / Max / Clamp

```cpp
int mn = min(a, b);
int mx = max(a, b);
int mn3 = min({a, b, c});                          // min of initializer list
int mx3 = max({a, b, c});
int cl = clamp(val, lo, hi);                       // val constrained to [lo, hi] (C++17)
auto [mnIt, mxIt] = minmax_element(v.begin(), v.end()); // iterators to min & max
int mnVal = *min_element(v.begin(), v.end());
int mxVal = *max_element(v.begin(), v.end());
```

## 5.3 Reverse / Rotate / Shuffle

```cpp
reverse(v.begin(), v.end());                       // reverse order
rotate(v.begin(), v.begin()+k, v.end());           // rotate left by k
// shuffle(v.begin(), v.end(), rng);              // need mt19937 rng(seed)
```

## 5.4 Permutations

```cpp
sort(v.begin(), v.end());                          // MUST start sorted
do {
    // process permutation v
} while(next_permutation(v.begin(), v.end()));
// prev_permutation for previous
```

## 5.5 Binary search (SORTED range required)

```cpp
bool found = binary_search(v.begin(), v.end(), x);       // x present?
auto lb = lower_bound(v.begin(), v.end(), x);            // first element >= x
auto ub = upper_bound(v.begin(), v.end(), x);            // first element > x
int idx_lb = (int)(lb - v.begin());                      // index
int count_eq = (int)(ub - lb);                           // elements == x
```

## 5.6 Count / Find

```cpp
int c = count(v.begin(), v.end(), x);            // occurrences of x
int c2 = count_if(v.begin(), v.end(), pred);     // count matching predicate
auto it = find(v.begin(), v.end(), x);           // first x or end()
auto it2 = find_if(v.begin(), v.end(), pred);    // first matching predicate
```

## 5.7 Accumulate (SUM — overflow trap)

```cpp
ll sum = accumulate(v.begin(), v.end(), 0LL);    // ALWAYS 0LL for long long!
// using 0 (int) causes overflow if sum > 2^31
```

## 5.8 Transform / Fill / Generate

```cpp
transform(v.begin(), v.end(), v.begin(), [](int x){ return x*2; }); // in-place
fill(v.begin(), v.end(), val);                   // all = val
fill_n(v.begin(), n, val);                       // first n = val
generate(v.begin(), v.end(), rng);               // fill via generator function
```

## 5.9 Unique / deduplicate (sorted only)

```cpp
sort(v.begin(), v.end());
v.erase(unique(v.begin(), v.end()), v.end());    // remove consecutive duplicates
```

## 5.10 Nth element (O(n) selection)

```cpp
nth_element(v.begin(), v.begin()+k, v.end());    // v[k] is k-th smallest
```

## 5.11 Example: read, sort, dedup, print

```cpp
int n; cin >> n;
vi v(n);
for(int& x : v) cin >> x;
sort(v.begin(), v.end());
v.erase(unique(v.begin(), v.end()), v.end());
for(int x : v) cout << x << ' ';
cout << '\n';
```

## 5.12 Other useful algorithms (<algorithm> / <numeric>)

```cpp
partial_sum(v.begin(), v.end(), out.begin());       // prefix sums into out
adjacent_find(v.begin(), v.end());                   // first equal adjacent pair
lexicographical_compare(a.begin(), a.end(), b.begin(), b.end()); // a < b lexicographically
set_union(a.begin(), a.end(), b.begin(), b.end(), out);   // sorted set ops → output iterator
set_intersection(a.begin(), a.end(), b.begin(), b.end(), out);
set_difference(a.begin(), a.end(), b.begin(), b.end(), out);
set_symmetric_difference(a.begin(), a.end(), b.begin(), b.end(), out);
includes(a.begin(), a.end(), b.begin(), b.end());    // is b a subset of a (sorted)?
partition(v.begin(), v.end(), pred);                 // rearrange so pred-true first
stable_partition(v.begin(), v.end(), pred);          // stable version
merge(a.begin(), a.end(), b.begin(), b.end(), out);  // merge two sorted ranges
inplace_merge(v.begin(), mid, v.end());              // merge two adjacent sorted ranges
next_permutation(v.begin(), v.end());                // next lexicographic permutation
prev_permutation(v.begin(), v.end());                // previous
```

---

[pagebreak]

# 6. Math & Number Theory

The most copy-paste-heavy section. Includes pgcd (gcd), ppcm (lcm), modular arithmetic, primes, combinatorics.

## 6.1 PGCD / GCD (Euclid)

```cpp
// pgcd(48, 18) = 6 ; pgcd(0, b) = b
int pgcd(int a, int b){
    while(b){ int t = a % b; a = b; b = t; }
    return a;
}
ll pgcd_ll(ll a, ll b){
    while(b){ ll t = a % b; a = b; b = t; }
    return a;
}
// C++17 also: std::gcd(a, b) in <numeric>
```

## 6.2 PPCM / LCM (divide first to avoid overflow)

```cpp
int ppcm(int a, int b){ return a / pgcd(a, b) * b; }
ll ppcm_ll(ll a, ll b){ return a / pgcd_ll(a, b) * b; }
// C++17: std::lcm(a, b) in <numeric>
```

## 6.3 Extended Euclid (ax + by = pgcd(a,b))

```cpp
ll extGcd(ll a, ll b, ll &x, ll &y){
    if(b == 0){ x = 1; y = 0; return a; }
    ll x1, y1;
    ll g = extGcd(b, a % b, x1, y1);
    x = y1;
    y = x1 - (a / b) * y1;
    return g;
}
```

## 6.4 Modular inverse (a^{-1} mod m, gcd(a,m)=1)

```cpp
ll modInv(ll a, ll m){
    ll x, y;
    extGcd(a % m, m, x, y);
    return (x % m + m) % m;
}
// If m is prime: modInv(a, m) = modPow(a, m-2, m)  (Fermat)
```

## 6.5 Fast modular exponentiation (a^b % m)

```cpp
ll modPow(ll a, ll b, ll m){
    ll r = 1 % m; a %= m; if(a < 0) a += m;
    while(b > 0){
        if(b & 1) r = (r * a) % m;
        a = (a * a) % m;
        b >>= 1;
    }
    return r;
}
// modPow(2, 10, 1000) = 24
```

## 6.6 nCr % MOD (MOD prime, precompute factorials)

```cpp
const int MAXN = 200005;
const ll MOD = 1e9 + 7;
ll fact[MAXN], invFact[MAXN];

void precomputeFactorials(){
    fact[0] = 1;
    for(int i = 1; i < MAXN; i++) fact[i] = fact[i-1] * i % MOD;
    invFact[MAXN-1] = modPow(fact[MAXN-1], MOD - 2, MOD);
    for(int i = MAXN-2; i >= 0; i--) invFact[i] = invFact[i+1] * (i+1) % MOD;
}
ll nCr(int n, int r){
    if(r < 0 || r > n) return 0;
    return fact[n] * invFact[r] % MOD * invFact[n-r] % MOD;
}
// Call precomputeFactorials() once at start of main()
```

## 6.7 Primality test (Miller-Rabin, deterministic 64-bit)

```cpp
bool isPrime(ll n){
    if(n < 2) return false;
    for(ll p : {2,3,5,7,11,13,17,19,23,29,31,37})
        if(n % p == 0) return n == p;
    ll d = n - 1; int s = 0;
    while(d % 2 == 0){ d /= 2; s++; }
    for(ll a : {2,3,5,7,11,13,17,19,23,29,31,37}){
        if(a >= n) continue;
        ll x = modPow(a, d, n);
        if(x == 1 || x == n - 1) continue;
        bool comp = true;
        for(int r = 1; r < s; r++){
            x = (x * x) % n;
            if(x == n - 1){ comp = false; break; }
        }
        if(comp) return false;
    }
    return true;
}
```

## 6.8 Sieve of Eratosthenes (primes up to N)

```cpp
vector<int> primes;
bool isComp[MAXN];
void sieve(int n){
    for(int i = 2; i <= n; i++){
        if(!isComp[i]){
            primes.push_back(i);
            for(ll j = 1LL*i*i; j <= n; j += i) isComp[j] = true;
        }
    }
}
// Call sieve(100000) once; then use primes[]
```

## 6.9 Prime factorization

```cpp
vector<pair<int,int>> factorize(int n){
    vector<pair<int,int>> res;
    for(int p : primes){
        if(1LL*p*p > n) break;
        if(n % p == 0){
            int e = 0;
            while(n % p == 0){ n /= p; e++; }
            res.push_back({p, e});
        }
    }
    if(n > 1) res.push_back({n, 1});
    return res;
}
```

## 6.10 Euler totient phi(n)

```cpp
int phi(int n){
    int res = n;
    for(int p : primes){
        if(1LL*p*p > n) break;
        if(n % p == 0){
            while(n % p == 0) n /= p;
            res -= res / p;
        }
    }
    if(n > 1) res -= res / n;
    return res;
}
```

## 6.11 Modular arithmetic helpers

```cpp
ll add(ll a, ll b, ll m){ return (a + b) % m; }
ll sub(ll a, ll b, ll m){ return (a % m - b % m + m) % m; }
ll mul(ll a, ll b, ll m){ return (a % m) * (b % m) % m; }
ll div_mod(ll a, ll b, ll m){ return mul(a, modInv(b, m), m); }  // a / b mod m
```

## 6.12 Example: pgcd + ppcm + modPow demo

```cpp
void solve(){
    cout << pgcd(48, 18) << '\n';       // 6
    cout << ppcm(48, 18) << '\n';       // 144
    cout << modPow(2, 10, 1000) << '\n'; // 24
    cout << isPrime(97) << '\n';         // 1
}
```

---

[pagebreak]

# 7. Containers: stack, queue, deque, priority_queue, pair, tuple

## 7.1 Pair

```cpp
using pii = pair<int,int>;
using pll = pair<ll,ll>;

pii p1(3, 5);              // pair(3, 5)
pii p2 = {3, 5};
int a = p1.first;          // 3
int b = p1.second;         // 5

vector<pii> vp = {{2,5},{1,3},{2,4}};
sort(vp.begin(), vp.end());            // by first then second
sort(vp.begin(), vp.end(), [](const pii& x, const pii& y){
    return x.second < y.second;        // by second
});
```

## 7.2 Tuple

```cpp
#include <tuple>   // in bits/stdc++.h
using tiii = tuple<int,int,int>;
tiii t(1, 2, 3);
int x = get<0>(t);           // 1
auto [a, b, c] = t;          // structured binding C++17
```

## 7.3 Stack (LIFO)

```cpp
stack<int> st;
st.push(5); st.push(3);
st.top();                    // 3
st.pop();
st.empty(); st.size();
```

## 7.4 Queue (FIFO) — for BFS

```cpp
queue<int> q;
q.push(5); q.push(3);
q.front();                   // 5
q.back();                    // 3
q.pop();
q.empty(); q.size();
```

## 7.5 Deque (double-ended)

```cpp
deque<int> dq;
dq.push_back(5); dq.push_front(3);   // add both ends
dq.pop_back(); dq.pop_front();       // remove both ends
dq.front(); dq.back();
dq[0];                               // random access O(1)
```

## 7.6 Priority Queue (heap)

```cpp
// MAX-heap: largest on top (default)
priority_queue<int> pq;
pq.push(5); pq.push(3); pq.push(7);
pq.top();                    // 7
pq.pop();

// MIN-heap: smallest on top (Dijkstra)
priority_queue<int, vector<int>, greater<int>> pqMin;
pqMin.top();                 // smallest

// Pairs: sorts by first, then second
priority_queue<pii> pqp;

// Min-heap of pairs: (dist, node) for Dijkstra
priority_queue<pii, vector<pii>, greater<pii>> pq;
pq.push({0, 1});
auto [d, u] = pq.top(); pq.pop();
```

## 7.7 Example: BFS with queue

```cpp
void bfs(int start, const vvi& adj){
    int n = (int)adj.size();
    vector<bool> vis(n, false);
    queue<int> q;
    q.push(start); vis[start] = true;
    while(!q.empty()){
        int u = q.front(); q.pop();
        for(int v : adj[u]) if(!vis[v]){ vis[v] = true; q.push(v); }
    }
}
```

## 7.8 Example: Dijkstra with priority_queue

```cpp
void dijkstra(int start, const vector<vpii>& adj){
    int n = (int)adj.size();
    vector<ll> dist(n, INFLL);
    priority_queue<pll, vector<pll>, greater<pll>> pq; // (dist, node)
    dist[start] = 0;
    pq.push({0, start});
    while(!pq.empty()){
        auto [d, u] = pq.top(); pq.pop();
        if(d > dist[u]) continue;
        for(auto [w, v] : adj[u]){
            if(dist[u] + w < dist[v]){
                dist[v] = dist[u] + w;
                pq.push({dist[v], v});
            }
        }
    }
}
```

---

[pagebreak]

# 8. Advanced Data Structures: Fenwick, Segment Tree, DSU, Sparse Table

## 8.1 Fenwick Tree / Binary Indexed Tree (BIT)

Point update + prefix sum. 1-indexed. O(log n).

```cpp
struct Fenwick {
    int n;
    vector<ll> bit;
    Fenwick(int n_) : n(n_), bit(n_ + 1, 0) {}
    void add(int i, ll val){          // add val to index i (1-indexed)
        for(; i <= n; i += i & (-i)) bit[i] += val;
    }
    ll query(int i){                  // prefix sum [1..i]
        ll s = 0;
        for(; i > 0; i -= i & (-i)) s += bit[i];
        return s;
    }
    ll range(int l, int r){           // sum [l..r]
        return query(r) - query(l - 1);
    }
};
// Usage:
// Fenwick fw(n);
// fw.add(i, val);
// fw.range(l, r);
```

## 8.2 Segment Tree (iterative, point update + range sum)

0-indexed interface. O(log n).

```cpp
struct SegTree {
    int n;
    vector<ll> t;
    SegTree(int n_) : n(n_), t(2 * n_, 0) {}
    void build(const vector<ll>& a){
        for(int i = 0; i < n; i++) t[n + i] = a[i];
        for(int i = n - 1; i > 0; i--) t[i] = t[2*i] + t[2*i+1];
    }
    void set(int p, ll val){          // set index p (0-indexed) to val
        for(t[p + n] = val, p = (p + n) / 2; p > 0; p /= 2)
            t[p] = t[2*p] + t[2*p+1];
    }
    ll query(int l, int r){           // range sum [l, r) half-open
        ll res = 0;
        for(l += n, r += n; l < r; l >>= 1, r >>= 1){
            if(l & 1) res += t[l++];
            if(r & 1) res += t[--r];
        }
        return res;
    }
};
```

## 8.3 DSU / Union-Find

Path compression + union by size. O(alpha(n)).

```cpp
struct DSU {
    vector<int> parent, sz;
    DSU(int n) : parent(n), sz(n, 1) {
        iota(parent.begin(), parent.end(), 0);
    }
    int find(int x){
        while(parent[x] != x){
            parent[x] = parent[parent[x]];  // path halving
            x = parent[x];
        }
        return x;
    }
    bool unite(int a, int b){
        a = find(a); b = find(b);
        if(a == b) return false;
        if(sz[a] < sz[b]) swap(a, b);
        parent[b] = a; sz[a] += sz[b];
        return true;
    }
    bool same(int a, int b){ return find(a) == find(b); }
    int size(int x){ return sz[find(x)]; }
};
```

## 8.4 Sparse Table (static range query, O(1) after O(n log n) build)

Good for range minimum/maximum (idempotent operations only — min, max, gcd, AND, OR). NOT for sum.

```cpp
struct SparseTable {
    int n, k;
    vector<vector<ll>> st;
    vector<int> lg2;
    SparseTable(const vector<ll>& a){
        n = (int)a.size();
        k = 0; while((1 << k) <= n) k++;
        st.assign(k, vector<ll>(n));
        lg2.resize(n + 1);
        lg2[1] = 0;
        for(int i = 2; i <= n; i++) lg2[i] = lg2[i/2] + 1;
        st[0] = a;
        for(int j = 1; j < k; j++)
            for(int i = 0; i + (1 << j) <= n; i++)
                st[j][i] = min(st[j-1][i], st[j-1][i + (1 << (j-1))]);
    }
    ll query(int l, int r){           // min on [l, r] inclusive
        int j = lg2[r - l + 1];
        return min(st[j][l], st[j][r - (1 << j) + 1]);
    }
};
```

---

[pagebreak]

# 9. Graphs: BFS, DFS, Dijkstra, Floyd, Topological Sort, MST

Nodes 0-indexed unless noted. `adj[u]` = list of neighbors.

## 9.1 Graph representation

```cpp
int n, m;
vvi adj(n);                          // unweighted: adj[u] = neighbors
vector<vpii> wadj(n);                // weighted: wadj[u] = {(weight, v), ...}

void addEdge(int u, int v, bool directed = false){
    adj[u].push_back(v);
    if(!directed) adj[v].push_back(u);
}
void addWeighted(int u, int v, int w, bool directed = false){
    wadj[u].push_back({w, v});
    if(!directed) wadj[v].push_back({w, u});
}
```

## 9.2 BFS — shortest path in unweighted graph

```cpp
vector<int> bfs(int start, const vvi& adj){
    int n = (int)adj.size();
    vector<int> dist(n, -1);
    queue<int> q;
    dist[start] = 0; q.push(start);
    while(!q.empty()){
        int u = q.front(); q.pop();
        for(int v : adj[u]) if(dist[v] == -1){
            dist[v] = dist[u] + 1;
            q.push(v);
        }
    }
    return dist;   // dist[v] = shortest distance, -1 if unreachable
}
```

## 9.3 DFS (recursive + iterative)

```cpp
// Recursive
vector<bool> vis;
vector<int> order;
void dfs(int u, const vvi& adj){
    vis[u] = true;
    order.push_back(u);
    for(int v : adj[u]) if(!vis[v]) dfs(v, adj);
}

// Iterative (avoid stack overflow on deep graphs)
vector<int> dfsIter(int start, const vvi& adj){
    int n = (int)adj.size();
    vector<bool> vis(n, false);
    stack<int> st;
    st.push(start);
    vector<int> ord;
    while(!st.empty()){
        int u = st.top(); st.pop();
        if(vis[u]) continue;
        vis[u] = true;
        ord.push_back(u);
        for(int v : adj[u]) if(!vis[v]) st.push(v);
    }
    return ord;
}
```

## 9.4 Cycle detection (undirected)

```cpp
bool hasCycle(int u, int parent, const vvi& adj, vector<bool>& vis){
    vis[u] = true;
    for(int v : adj[u]){
        if(!vis[v]){
            if(hasCycle(v, u, adj, vis)) return true;
        } else if(v != parent){
            return true;   // back-edge -> cycle
        }
    }
    return false;
}
```

## 9.5 Dijkstra — shortest path weighted (non-negative)

```cpp
vector<ll> dijkstra(int start, const vector<vpii>& adj){
    int n = (int)adj.size();
    vector<ll> dist(n, INFLL);
    priority_queue<pll, vector<pll>, greater<pll>> pq; // (dist, node)
    dist[start] = 0;
    pq.push({0, start});
    while(!pq.empty()){
        auto [d, u] = pq.top(); pq.pop();
        if(d > dist[u]) continue;
        for(auto [w, v] : adj[u]){
            if(dist[u] + w < dist[v]){
                dist[v] = dist[u] + w;
                pq.push({dist[v], v});
            }
        }
    }
    return dist;
}
```

## 9.6 Floyd-Warshall — all pairs shortest path (O(n^3))

```cpp
// dist[i][j] = weight or INF; dist[i][i] = 0
for(int k = 0; k < n; k++)
    for(int i = 0; i < n; i++)
        for(int j = 0; j < n; j++)
            if(dist[i][k] < INFLL && dist[k][j] < INFLL)
                dist[i][j] = min(dist[i][j], dist[i][k] + dist[k][j]);
```

## 9.7 Topological Sort (DAG) — Kahn's algorithm

```cpp
vector<int> topoSort(int n, const vvi& adj){
    vector<int> indeg(n, 0);
    for(int u = 0; u < n; u++)
        for(int v : adj[u]) indeg[v]++;
    queue<int> q;
    for(int i = 0; i < n; i++) if(indeg[i] == 0) q.push(i);
    vector<int> order;
    while(!q.empty()){
        int u = q.front(); q.pop();
        order.push_back(u);
        for(int v : adj[u]) if(--indeg[v] == 0) q.push(v);
    }
    return order;   // size == n iff DAG
}
```

## 9.8 MST — Kruskal (needs DSU)

```cpp
struct Edge { int u, v, w; };
bool cmp(const Edge& a, const Edge& b){ return a.w < b.w; }

ll kruskal(int n, vector<Edge>& edges){
    sort(edges.begin(), edges.end(), cmp);
    DSU dsu(n);
    ll total = 0;
    for(auto& e : edges){
        if(dsu.unite(e.u, e.v)) total += e.w;
    }
    return total;
}
```

---

[pagebreak]

# 10. Dynamic Programming Patterns

DP = recursion + memoization, or bottom-up table. Most CF DP is 1D or 2D.

## 10.1 Fibonacci — top-down (memo)

```cpp
vector<int> memo;
int fib(int n){
    if(n <= 1) return n;
    if(memo[n] != -1) return memo[n];
    return memo[n] = fib(n-1) + fib(n-2);
}
// init: memo.assign(n+1, -1);
```

## 10.2 Fibonacci — bottom-up

```cpp
vector<int> dp(n + 1);
dp[0] = 0; dp[1] = 1;
for(int i = 2; i <= n; i++) dp[i] = dp[i-1] + dp[i-2];
```

## 10.3 Knapsack 0/1 (classic DP template)

```cpp
// items: weight w[i], value v[i], capacity W
vector<vector<int>> dp(n + 1, vector<int>(W + 1, 0));
for(int i = 1; i <= n; i++){
    for(int j = 0; j <= W; j++){
        dp[i][j] = dp[i-1][j];
        if(j >= w[i-1]) dp[i][j] = max(dp[i][j], dp[i-1][j - w[i-1]] + v[i-1]);
    }
}
int ans = dp[n][W];
```

### Space-optimized knapsack (1D)

```cpp
vector<int> dp(W + 1, 0);
for(int i = 0; i < n; i++)
    for(int j = W; j >= w[i]; j--)   // descending to use previous row
        dp[j] = max(dp[j], dp[j - w[i]] + v[i]);
```

## 10.4 Longest Increasing Subsequence (LIS) — O(n log n)

```cpp
int lis(const vi& a){
    vector<int> tails;   // tails[i] = min ending value of IS of length i+1
    for(int x : a){
        auto it = lower_bound(tails.begin(), tails.end(), x);
        if(it == tails.end()) tails.push_back(x);
        else *it = x;
    }
    return (int)tails.size();
}
```

## 10.5 Coin change (min coins)

```cpp
vector<int> dp(amount + 1, INF);
dp[0] = 0;
for(int i = 1; i <= amount; i++)
    for(int c : coins)
        if(i >= c) dp[i] = min(dp[i], dp[i - c] + 1);
int ans = (dp[amount] == INF) ? -1 : dp[amount];
```

## 10.6 DP on grid (paths, min path sum)

```cpp
// dp[i][j] = answer for cell (i,j)
for(int i = 0; i < n; i++)
    for(int j = 0; j < m; j++){
        if(i == 0 && j == 0){ dp[i][j] = grid[i][j]; continue; }
        int best = INF;
        if(i > 0) best = min(best, dp[i-1][j]);
        if(j > 0) best = min(best, dp[i][j-1]);
        dp[i][j] = best + grid[i][j];
    }
```

## 10.7 Key DP tips for CF

- State = "what do I need to remember?" (position, count, last value, mask...)
- Use `vector<vector<int>>` for 2D DP, initialize with INF or -1.
- Top-down: `memo[sentinel]` to detect uncomputed.
- Bottom-up: iterate in dependency order.
- Watch overflow: use `ll` for DP values, add with care.
- Memory limit: roll array to 1D/2D rolling when n is large.

---

[pagebreak]

# 11. Greedy, Two Pointers, Sliding Window, Prefix/Suffix Sums

## 11.1 Prefix sums (range sum queries O(1))

```cpp
// 1D
vector<ll> pref(n + 1, 0);
for(int i = 0; i < n; i++) pref[i + 1] = pref[i] + a[i];
// sum [l, r] inclusive = pref[r + 1] - pref[l]

// 2D (grid)
vector<vector<ll>> pref(n + 1, vector<ll>(m + 1, 0));
for(int i = 0; i < n; i++)
    for(int j = 0; j < m; j++)
        pref[i+1][j+1] = pref[i][j+1] + pref[i+1][j] - pref[i][j] + grid[i][j];
// sum of subgrid (r1,c1)..(r2,c2) inclusive:
// pref[r2+1][c2+1] - pref[r1][c2+1] - pref[r2+1][c1] + pref[r1][c1]
```

## 11.2 Suffix sums

```cpp
vector<ll> suff(n + 1, 0);
for(int i = n - 1; i >= 0; i--) suff[i] = suff[i + 1] + a[i];
```

## 11.3 Two pointers (sorted array)

```cpp
// find pair with sum = target
int l = 0, r = n - 1;
while(l < r){
    int s = a[l] + a[r];
    if(s == target) { /* found */ break; }
    if(s < target) l++; else r--;
}

// count pairs satisfying condition
ll count = 0;
for(int l = 0, r = n - 1; l < r; ){
    if(condition(a[l], a[r])){ count += r - l; l++; }
    else r--;
}
```

## 11.4 Sliding window (fixed size k)

```cpp
ll sum = 0;
for(int i = 0; i < k; i++) sum += a[i];
ll best = sum;
for(int i = k; i < n; i++){
    sum += a[i] - a[i - k];
    best = max(best, sum);
}
```

## 11.5 Sliding window (variable size — two pointers)

```cpp
// longest subarray with sum <= limit
int l = 0;
ll sum = 0;
int best = 0;
for(int r = 0; r < n; r++){
    sum += a[r];
    while(sum > limit && l <= r){ sum -= a[l]; l++; }
    best = max(best, r - l + 1);
}
```

## 11.6 Greedy patterns

```cpp
// Activity selection: sort by end time, pick earliest finishing
sort(intervals.begin(), intervals.end(), [](auto& a, auto& b){
    return a.second < b.second;
});
int lastEnd = -INF, count = 0;
for(auto& [s, e] : intervals){
    if(s >= lastEnd){ count++; lastEnd = e; }
}

// Coin change greedy (only works for canonical coin systems)
sort(coins.begin(), coins.end(), greater<int>());
int count = 0;
for(int c : coins){
    count += amount / c;
    amount %= c;
}
```

## 11.7 Example: max subarray sum (Kadane)

```cpp
ll best = -INFLL, cur = 0;
for(int x : a){
    cur = max<ll>(x, cur + x);
    best = max(best, cur);
}
```

---

[pagebreak]

# 12. Binary Search (on value + on answer)

## 12.1 Binary search on value (sorted array)

```cpp
bool found = binary_search(v.begin(), v.end(), x);
auto lb = lower_bound(v.begin(), v.end(), x);   // first >= x
auto ub = upper_bound(v.begin(), v.end(), x);   // first > x
int idx = (int)(lb - v.begin());
```

## 12.2 Binary search on answer (monotonic predicate)

Template: find min/max X such that `check(X)` is true, where check is monotonic.

```cpp
// Find minimum X such that check(X) == true
// check must be: false, false, ..., false, true, true, ..., true
ll lo = 0, hi = 1e18, ans = -1;
while(lo <= hi){
    ll mid = lo + (hi - lo) / 2;
    if(check(mid)){
        ans = mid;
        hi = mid - 1;     // try smaller
    } else {
        lo = mid + 1;     // need larger
    }
}
// ans = minimum X (or -1 if none)
```

### Variant: find maximum X such that check(X) == true

```cpp
ll lo = 0, hi = 1e18, ans = -1;
while(lo <= hi){
    ll mid = lo + (hi - lo) / 2;
    if(check(mid)){
        ans = mid;
        lo = mid + 1;     // try larger
    } else {
        hi = mid - 1;
    }
}
```

## 12.3 Custom binary search on integers (when range is known)

```cpp
// first index i in [0, n) such that ok(i) is true; ok is monotonic
int firstTrue(int n, function<bool(int)> ok){
    int lo = 0, hi = n;   // answer in [0, n]
    while(lo < hi){
        int mid = lo + (hi - lo) / 2;
        if(ok(mid)) hi = mid;
        else lo = mid + 1;
    }
    return lo;   // == n if none
}
```

## 12.4 Example: aggressive cows (classic binary search on answer)

```cpp
// stalls[] sorted; place k cows, maximize minimum distance
bool canPlace(ll d, const vi& stalls, int k){
    int cnt = 1, last = stalls[0];
    for(int i = 1; i < (int)stalls.size(); i++)
        if(stalls[i] - last >= d){ cnt++; last = stalls[i]; }
    return cnt >= k;
}

void solve(){
    int n, k; cin >> n >> k;
    vi stalls(n);
    for(int& x : stalls) cin >> x;
    sort(stalls.begin(), stalls.end());
    ll lo = 0, hi = stalls.back() - stalls.front(), ans = 0;
    while(lo <= hi){
        ll mid = lo + (hi - lo) / 2;
        if(canPlace(mid, stalls, k)){ ans = mid; lo = mid + 1; }
        else hi = mid - 1;
    }
    cout << ans << '\n';
}
```

---

[pagebreak]

# 13. Recursion & Backtracking

## 13.1 Simple recursion

```cpp
void solve(int i, int n){
    if(i == n){ /* base case */ return; }
    // do something
    solve(i + 1, n);
}
// call: solve(0, n);
```

## 13.2 Generate all subsets (power set)

```cpp
void subsets(int i, int n, const vi& a, vi& cur){
    if(i == n){
        // process cur
        return;
    }
    // exclude a[i]
    subsets(i + 1, n, a, cur);
    // include a[i]
    cur.push_back(a[i]);
    subsets(i + 1, n, a, cur);
    cur.pop_back();
}
```

## 13.3 Generate all permutations

```cpp
// Using STL (easiest):
sort(v.begin(), v.end());
do {
    // process v
} while(next_permutation(v.begin(), v.end()));

// Manual backtracking:
void permute(int i, vi& a){
    if(i == (int)a.size()){ /* process a */ return; }
    for(int j = i; j < (int)a.size(); j++){
        swap(a[i], a[j]);
        permute(i + 1, a);
        swap(a[i], a[j]);   // backtrack
    }
}
```

## 13.4 Combination sum (backtracking with pruning)

```cpp
void comb(int i, int target, const vi& a, vi& cur, vector<vi>& res){
    if(target == 0){ res.push_back(cur); return; }
    if(i == (int)a.size() || target < 0) return;
    // skip a[i]
    comb(i + 1, target, a, cur, res);
    // take a[i]
    cur.push_back(a[i]);
    comb(i, target - a[i], a, cur, res);   // i (not i+1) = unlimited reuse
    cur.pop_back();
}
```

## 13.5 N-Queens style (backtracking with validity check)

```cpp
bool ok(int row, int col, const vi& queens){
    for(int r = 0; r < row; r++){
        int c = queens[r];
        if(c == col) return false;
        if(abs(c - col) == row - r) return false;
    }
    return true;
}

void nqueens(int row, int n, vi& queens, vector<vi>& res){
    if(row == n){ res.push_back(queens); return; }
    for(int col = 0; col < n; col++){
        if(ok(row, col, queens)){
            queens[row] = col;
            nqueens(row + 1, n, queens, res);
        }
    }
}
```

## 13.6 Recursion tips

- Always have a base case that terminates.
- Pass by reference (`vi&`) to avoid copying; backtrack by undoing changes.
- For deep recursion (n > 1e4), consider iterative or increase stack (not portable on CF).
- Exponential = 2^n: feasible only for n <= ~20.

---

[pagebreak]

# 14. Bit Manipulation

Essential for masks, subsets, and low-level tricks.

## 14.1 Basic operations

```cpp
int x = 13;  // 1101
x & (1 << i);            // test bit i
x | (1 << i);            // set bit i
x & ~(1 << i);           // clear bit i
x ^ (1 << i);            // toggle bit i
x & -x;                  // lowest set bit (e.g. 12 -> 4)
x & (x - 1);             // clear lowest set bit
__builtin_popcount(x);   // number of set bits (int)
__builtin_popcountll(x); // for long long
__builtin_ctz(x);        // count trailing zeros
__builtin_clz(x);        // count leading zeros
```

## 14.2 Iterate all submasks of mask

```cpp
for(int sub = mask; ; sub = (sub - 1) & mask){
    // process sub
    if(sub == 0) break;
}
// includes mask and 0
```

## 14.3 Iterate all subsets of size k (Gosper's hack)

```cpp
int comb = (1 << k) - 1;
while(comb < (1 << n)){
    // process comb
    int x = comb & -comb, y = comb + x;
    comb = ((comb & ~y) / x >> 1) | y;
}
```

## 14.4 Bitmask DP template (n <= 20)

```cpp
int dp[1 << n];
dp[0] = 0;
for(int mask = 0; mask < (1 << n); mask++){
    for(int i = 0; i < n; i++){
        if(!(mask & (1 << i))){
            int nmask = mask | (1 << i);
            dp[nmask] = max(dp[nmask], dp[mask] + value(mask, i));
        }
    }
}
```

## 14.5 Parity / XOR tricks

```cpp
x ^ x = 0;                      // XOR self = 0
x ^ 0 = x;
a ^ b ^ b = a;                  // cancel pairs
// Find missing number: XOR all indices and all values
```

## 14.6 Example: check if power of two

```cpp
bool isPow2(int x){ return x > 0 && (x & (x - 1)) == 0; }
```

---

[pagebreak]

# 15. Advanced String Algorithms: KMP, Z, Hashing

## 15.1 KMP — prefix function (pattern matching O(n+m))

```cpp
vector<int> prefixFunction(const string& s){
    int n = (int)s.size();
    vector<int> pi(n, 0);
    for(int i = 1; i < n; i++){
        int j = pi[i - 1];
        while(j > 0 && s[i] != s[j]) j = pi[j - 1];
        if(s[i] == s[j]) j++;
        pi[i] = j;
    }
    return pi;
}

// KMP search: find all occurrences of pattern in text
vector<int> kmpSearch(const string& text, const string& pattern){
    string s = pattern + "#" + text;
    vector<int> pi = prefixFunction(s);
    int m = (int)pattern.size();
    vector<int> occ;
    for(int i = m + 1; i < (int)s.size(); i++)
        if(pi[i] == m) occ.push_back(i - 2 * m);
    return occ;
}
```

## 15.2 Z-function (O(n))

```cpp
vector<int> zFunction(const string& s){
    int n = (int)s.size();
    vector<int> z(n, 0);
    int l = 0, r = 0;
    for(int i = 1; i < n; i++){
        if(i < r) z[i] = min(r - i, z[i - l]);
        while(i + z[i] < n && s[z[i]] == s[i + z[i]]) z[i]++;
        if(i + z[i] > r){ l = i; r = i + z[i]; }
    }
    return z;
}
// z[i] = longest common prefix of s and s[i..]
```

## 15.3 Rolling hash (Rabin-Karp)

```cpp
const ll MOD = 1e9 + 7;
const ll BASE = 131;

vector<ll> powB;
void initPow(int n){
    powB.assign(n + 1, 1);
    for(int i = 1; i <= n; i++) powB[i] = powB[i-1] * BASE % MOD;
}

vector<ll> buildHash(const string& s){
    int n = (int)s.size();
    vector<ll> h(n + 1, 0);
    for(int i = 0; i < n; i++)
        h[i + 1] = (h[i] * BASE + s[i]) % MOD;
    return h;
}

ll getHash(const vector<ll>& h, int l, int r){  // [l, r) 0-indexed
    return (h[r] - h[l] * powB[r - l] % MOD + MOD) % MOD;
}
```

## 15.4 Example: count pattern occurrences with KMP

```cpp
void solve(){
    string text, pattern;
    cin >> text >> pattern;
    auto occ = kmpSearch(text, pattern);
    cout << occ.size() << '\n';
    for(int pos : occ) cout << pos << ' ';
    cout << '\n';
}
```

---

[pagebreak]

# 16. Geometry Basics

Rare in CF but appears. Use `long double` for precision.

## 16.1 Point struct

```cpp
using ld = long double;
const ld EPS = 1e-9;

struct Pt {
    ld x, y;
    Pt operator+(const Pt& o) const { return {x + o.x, y + o.y}; }
    Pt operator-(const Pt& o) const { return {x - o.x, y - o.y}; }
    Pt operator*(ld k) const { return {x * k, y * k}; }
    ld dot(const Pt& o) const { return x * o.x + y * o.y; }
    ld cross(const Pt& o) const { return x * o.y - y * o.x; }
    ld dist2() const { return x * x + y * y; }
    ld dist() const { return sqrtl(dist2()); }
    bool operator==(const Pt& o) const {
        return fabsl(x - o.x) < EPS && fabsl(y - o.y) < EPS;
    }
};
```

## 16.2 Orientation / cross product

```cpp
// cross(O, A, B) > 0 => counter-clockwise turn
ld cross(const Pt& O, const Pt& A, const Pt& B){
    return (A - O).cross(B - O);
}
```

## 16.3 Distance between two points

```cpp
ld dist(const Pt& a, const Pt& b){
    return (a - b).dist();
}
```

## 16.4 Convex hull (Monotone chain, O(n log n))

```cpp
vector<Pt> convexHull(vector<Pt> pts){
    sort(pts.begin(), pts.end(), [](const Pt& a, const Pt& b){
        return a.x < b.x || (a.x == b.x && a.y < b.y);
    });
    vector<Pt> h(2 * pts.size());
    int k = 0;
    // lower hull
    for(int i = 0; i < (int)pts.size(); i++){
        while(k >= 2 && cross(h[k-2], h[k-1], pts[i]) <= 0) k--;
        h[k++] = pts[i];
    }
    // upper hull
    int lower = k + 1;
    for(int i = (int)pts.size() - 2; i >= 0; i--){
        while(k >= lower && cross(h[k-2], h[k-1], pts[i]) <= 0) k--;
        h[k++] = pts[i];
    }
    h.resize(k - 1);
    return h;
}
```

---

[pagebreak]

# 17. Common Codeforces Patterns (Ratings 1000–2200)

## Pattern 1: Read n, read array, answer per test case

```cpp
void solve(){
    int n; cin >> n;
    vi a(n);
    for(int& x : a) cin >> x;
    // process...
    cout << ans << '\n';
}
```

## Pattern 2: Frequency map then check condition

```cpp
map<int,int> freq;
for(int x : a) freq[x]++;
for(auto& [k, v] : freq){
    if(v >= 2){ /* duplicate found */ }
}
```

## Pattern 3: Sort + check adjacent

```cpp
sort(a.begin(), a.end());
for(int i = 1; i < n; i++){
    if(a[i] - a[i-1] <= d){ /* condition */ }
}
```

## Pattern 4: Prefix sum + answer queries O(1)

```cpp
vector<ll> pref(n + 1);
for(int i = 0; i < n; i++) pref[i+1] = pref[i] + a[i];
// query [l, r] = pref[r+1] - pref[l]
```

## Pattern 5: Greedy with priority_queue

```cpp
priority_queue<int> pq;
for(int x : a) pq.push(x);
// repeatedly take largest
while(!pq.empty()){ int x = pq.top(); pq.pop(); }
```

## Pattern 6: Binary search on answer

```cpp
// see section 12: lo, hi, mid, check(mid)
```

## Pattern 7: DSU for connectivity / components

```cpp
DSU dsu(n);
for(auto& [u, v] : edges) dsu.unite(u, v);
// count components:
set<int> comps;
for(int i = 0; i < n; i++) comps.insert(dsu.find(i));
cout << comps.size();
```

## Pattern 8: Coordinate compression

```cpp
// see section 4: map value -> rank
```

## Pattern 9: Two pointers / sliding window

```cpp
// see section 11
```

## Pattern 10: DP on 1D array

```cpp
// see section 10
```

## Rating guide (what to focus on)

| Rating | Focus |
|--------|-------|
| 1000–1200 | I/O, loops, conditions, basic array, sort, basic string |
| 1300–1500 | vector, map, set, greedy, two pointers, prefix sums, basic DP |
| 1600–1900 | binary search on answer, graphs (BFS/DFS/Dijkstra), DSU, segment tree, fenwick, more DP |
| 2000–2200 | advanced DS, flow, string algorithms, geometry, heavy DP, combinatorics, number theory |

---

[pagebreak]

# 18. Master Copy-Paste Snippets (drop into contest file)

Each block is self-contained. Copy the parts you need.

## 18.1 Fast I/O + boilerplate

```cpp
#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using vi = vector<int>;
using vll = vector<ll>;
using pii = pair<int,int>;
#define FAST_IO() do { ios::sync_with_stdio(false); cin.tie(nullptr); } while(0)
#define ALL(x) (x).begin(), (x).end()
#define SZ(x) ((int)(x).size())
const int INF = 1e9 + 7;
const ll INFLL = 1e18 + 7;
const int MOD = 1e9 + 7;

void solve(){
    // code
}

int main(){
    FAST_IO();
    int t = 1;
    cin >> t;
    while(t--) solve();
    return 0;
}
```

## 18.2 Read array of n ints

```cpp
int n; cin >> n;
vi a(n);
for(int& x : a) cin >> x;
```

## 18.3 Read grid n x m

```cpp
int n, m; cin >> n >> m;
vvi grid(n, vi(m));
for(int i = 0; i < n; i++)
    for(int j = 0; j < m; j++)
        cin >> grid[i][j];
```

## 18.4 Sort + unique

```cpp
sort(a.begin(), a.end());
a.erase(unique(a.begin(), a.end()), a.end());
```

## 18.5 Frequency count

```cpp
map<int,int> f;
for(int x : a) f[x]++;
```

## 18.6 Prefix sum

```cpp
vector<ll> pref(n + 1, 0);
for(int i = 0; i < n; i++) pref[i + 1] = pref[i] + a[i];
ll rangeSum = pref[r + 1] - pref[l];   // [l, r] inclusive
```

## 18.7 Binary search on answer

```cpp
ll lo = 0, hi = 1e18, ans = -1;
while(lo <= hi){
    ll mid = lo + (hi - lo) / 2;
    if(check(mid)){ ans = mid; hi = mid - 1; }
    else lo = mid + 1;
}
```

## 18.8 BFS shortest path

```cpp
vector<int> dist(n, -1);
queue<int> q;
dist[s] = 0; q.push(s);
while(!q.empty()){
    int u = q.front(); q.pop();
    for(int v : adj[u]) if(dist[v] == -1){
        dist[v] = dist[u] + 1;
        q.push(v);
    }
}
```

## 18.9 Dijkstra

```cpp
vector<ll> dist(n, INFLL);
priority_queue<pll, vector<pll>, greater<pll>> pq;
dist[s] = 0; pq.push({0, s});
while(!pq.empty()){
    auto [d, u] = pq.top(); pq.pop();
    if(d > dist[u]) continue;
    for(auto [w, v] : adj[u])
        if(dist[u] + w < dist[v]){
            dist[v] = dist[u] + w;
            pq.push({dist[v], v});
        }
}
```

## 18.10 DSU

```cpp
struct DSU {
    vector<int> p, s;
    DSU(int n) : p(n), s(n, 1) { iota(p.begin(), p.end(), 0); }
    int find(int x){ while(p[x] != x){ p[x] = p[p[x]]; x = p[x]; } return x; }
    bool unite(int a, int b){
        a = find(a); b = find(b);
        if(a == b) return false;
        if(s[a] < s[b]) swap(a, b);
        p[b] = a; s[a] += s[b];
        return true;
    }
};
```

## 18.11 Fenwick tree

```cpp
struct Fenwick {
    int n; vector<ll> b;
    Fenwick(int n_) : n(n_), b(n_ + 1, 0) {}
    void add(int i, ll v){ for(; i <= n; i += i & -i) b[i] += v; }
    ll qry(int i){ ll s = 0; for(; i > 0; i -= i & -i) s += b[i]; return s; }
    ll rng(int l, int r){ return qry(r) - qry(l - 1); }
};
```

## 18.12 Modular arithmetic

```cpp
ll modPow(ll a, ll b, ll m){
    ll r = 1 % m; a %= m; if(a < 0) a += m;
    while(b){ if(b & 1) r = r * a % m; a = a * a % m; b >>= 1; }
    return r;
}
int pgcd(int a, int b){ while(b){ int t = a % b; a = b; b = t; } return a; }
int ppcm(int a, int b){ return a / pgcd(a, b) * b; }
```

## 18.13 nCr % MOD

```cpp
const int MAXN = 200005;
ll fact[MAXN], invF[MAXN];
void initFact(){
    fact[0] = 1;
    for(int i = 1; i < MAXN; i++) fact[i] = fact[i-1] * i % MOD;
    invF[MAXN-1] = modPow(fact[MAXN-1], MOD - 2, MOD);
    for(int i = MAXN-2; i >= 0; i--) invF[i] = invF[i+1] * (i+1) % MOD;
}
ll nCr(int n, int r){
    if(r < 0 || r > n) return 0;
    return fact[n] * invF[r] % MOD * invF[n-r] % MOD;
}
```

## 18.14 KMP prefix function

```cpp
vector<int> piFunc(const string& s){
    int n = s.size(); vector<int> pi(n, 0);
    for(int i = 1; i < n; i++){
        int j = pi[i-1];
        while(j && s[i] != s[j]) j = pi[j-1];
        if(s[i] == s[j]) j++;
        pi[i] = j;
    }
    return pi;
}
```

## 18.15 LIS O(n log n)

```cpp
int lis(const vi& a){
    vector<int> tails;
    for(int x : a){
        auto it = lower_bound(tails.begin(), tails.end(), x);
        if(it == tails.end()) tails.push_back(x);
        else *it = x;
    }
    return tails.size();
}
```

---

## How to print to PDF for contest use

Open any `.md` in Edge, print → "Save as PDF", or use the provided PDF files in `pdfs/`. The snippets in `cpp_snippets/` compile standalone — copy any function block into your `.cpp`.

---

[pagebreak]

# 19. PBDS ordered_set + CF Pro Tips (from research)

## 19.1 PBDS ordered_set (order-statistics tree)

Extremely useful for "count elements less than X" and "k-th smallest" dynamically. Needs `__gnu_pbds`.

```cpp
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
using namespace __gnu_pbds;

// ordered_set: supports order_of_key(x) and find_by_order(k)
typedef tree<int, null_type, less<int>, rb_tree_tag,
             tree_order_statistics_node_update> ordered_set;

// os.order_of_key(x)  = number of elements strictly less than x
// os.find_by_order(k) = iterator to k-th smallest (0-based)
// os.insert(x), os.erase(x), os.size()

// Example: count inversions (elements to the left greater than current)
ordered_set os;
ll inversions = 0;
for(int i = (int)a.size() - 1; i >= 0; i--){
    inversions += os.order_of_key(a[i]);  // elements < a[i] seen so far (to the right)
    os.insert(a[i]);
}
```

## 19.2 CF Pro Ticks (from real templates)

### INF that won't overflow on addition

```cpp
const int INF = 0x3f3f3f3f;   // ~1e6, safe: INF + INF doesn't overflow int
const ll  INFLL = 0x3f3f3f3f3f3f3f3fll;
```

### `#define int long long` (common CF trick — prevents overflow everywhere)

```cpp
#define int long long
// now every 'int' is 64-bit; use 'signed main()' because main must return int
signed main(){
    FAST_IO();
    // ...
}
```

*(Use with care — it changes all ints. Only if you want maximum safety.)*

### Useful macros (copy-paste)

```cpp
#define FAST_IO() do { ios::sync_with_stdio(false); cin.tie(nullptr); } while(0)
#define ALL(x) (x).begin(), (x).end()
#define SZ(x) ((int)(x).size())
#define REP(i, n) for(int i = 0; i < (n); i++)
#define FOR(i, a, b) for(int i = (a); i < (b); i++)
#define FORD(i, a, b) for(int i = (a); i >= (b); i--)
```

### Bit tricks (recap, most-used)

```cpp
__builtin_popcount(x);      // # set bits (int)
__builtin_popcountll(x);    // # set bits (ll)
__builtin_ctz(x);           // trailing zeros
__builtin_clz(x);           // leading zeros
x & -x;                     // lowest set bit
for(int sub = mask; ; sub = (sub - 1) & mask){ if(!sub) break; } // all submasks
```

### equal_range (returns {lower, upper})

```cpp
auto [lo, hi] = equal_range(v.begin(), v.end(), x);  // sorted range
int count = hi - lo;  // number of elements == x
```

### 0-1 BFS (shortest path with edge weights 0 or 1)

```cpp
// Use deque: push_front for weight-0 edges, push_back for weight-1
deque<int> dq;
vector<int> dist(n, INF);
dist[s] = 0; dq.push_front(s);
while(!dq.empty()){
    int u = dq.front(); dq.pop_front();
    for(auto [v, w] : adj[u]){   // w is 0 or 1
        if(dist[u] + w < dist[v]){
            dist[v] = dist[u] + w;
            if(w == 0) dq.push_front(v);
            else       dq.push_back(v);
        }
    }
}
```

---

[pagebreak]

# 20. Advanced Topics (Ratings 2000–2200)

These appear in Div1-level / high-rated Codeforces problems. Copy-paste ready.

## 20.1 LCA — Lowest Common Ancestor (binary lifting, O(log n))

```cpp
// Tree adj, root at 0
int n, LOG;
vector<int> depth;
vector<vector<int>> up;  // up[v][k] = 2^k-th ancestor

void dfs_lca(int u, int p, const vvi& adj){
    up[u][0] = p;
    for(int k = 1; k < LOG; k++)
        if(up[u][k-1] != -1) up[u][k] = up[up[u][k-1]][k-1];
    for(int v : adj[u]) if(v != p){
        depth[v] = depth[u] + 1;
        dfs_lca(v, u, adj);
    }
}

void initLCA(int root, const vvi& adj){
    LOG = 1; while((1 << LOG) <= n) LOG++;
    up.assign(n, vector<int>(LOG, -1));
    depth.assign(n, 0);
    dfs_lca(root, -1, adj);
}

int lca(int u, int v){
    if(depth[u] < depth[v]) swap(u, v);
    int diff = depth[u] - depth[v];
    for(int k = 0; k < LOG; k++) if(diff & (1 << k)) u = up[u][k];
    if(u == v) return u;
    for(int k = LOG - 1; k >= 0; k--)
        if(up[u][k] != up[v][k]){ u = up[u][k]; v = up[v][k]; }
    return up[u][0];
}
int distTree(int u, int v){ return depth[u] + depth[v] - 2 * depth[lca(u, v)]; }
```

## 20.2 Dinic — Max Flow (O(E V^2), fast in practice)

```cpp
struct Dinic {
    struct Edge { int to, rev; ll cap; };
    int n;
    vector<vector<Edge>> g;
    vector<int> level, iter;
    Dinic(int n_) : n(n_), g(n_), level(n_), iter(n_) {}
    void addEdge(int from, int to, ll cap){
        g[from].push_back({to, (int)g[to].size(), cap});
        g[to].push_back({from, (int)g[from].size() - 1, 0});
    }
    bool bfs(int s, int t){
        fill(level.begin(), level.end(), -1);
        queue<int> q; level[s] = 0; q.push(s);
        while(!q.empty()){
            int u = q.front(); q.pop();
            for(auto& e : g[u])
                if(e.cap > 0 && level[e.to] < 0){
                    level[e.to] = level[u] + 1;
                    q.push(e.to);
                }
        }
        return level[t] >= 0;
    }
    ll dfs(int u, int t, ll f){
        if(u == t) return f;
        for(int &i = iter[u]; i < (int)g[u].size(); i++){
            Edge& e = g[u][i];
            if(e.cap > 0 && level[u] < level[e.to]){
                ll d = dfs(e.to, t, min(f, e.cap));
                if(d > 0){ e.cap -= d; g[e.to][e.rev].cap += d; return d; }
            }
        }
        return 0;
    }
    ll maxFlow(int s, int t){
        ll flow = 0;
        while(bfs(s, t)){
            fill(iter.begin(), iter.end(), 0);
            ll f;
            while((f = dfs(s, t, INFLL)) > 0) flow += f;
        }
        return flow;
    }
};
```

## 20.3 Li Chao Tree — dynamic convex hull trick (min/max lines)

```cpp
// Min version: insert line y = m*x + b, query min at x
const ll INF_L = 4e18;
struct Line { ll m, b; ll eval(ll x){ return m * x + b; } };
struct LiChao {
    int n; vector<Line> tree;
    LiChao(int n_) : n(n_), tree(4 * n_, {0, INF_L}) {}
    void insert(Line newLine, int node, int l, int r){
        int mid = (l + r) / 2;
        Line cur = tree[node];
        bool left = newLine.eval(l) < cur.eval(l);
        bool mid_ = newLine.eval(mid) < cur.eval(mid);
        if(mid_) swap(tree[node], newLine);
        if(r - l == 1) return;
        if(left != mid_) insert(newLine, 2*node, l, mid);
        else insert(newLine, 2*node+1, mid, r);
    }
    void insert(Line ln){ insert(ln, 1, 0, n); }
    ll query(int x, int node, int l, int r){
        ll res = tree[node].eval(x);
        if(r - l == 1) return res;
        int mid = (l + r) / 2;
        if(x < mid) res = min(res, query(x, 2*node, l, mid));
        else res = min(res, query(x, 2*node+1, mid, r));
        return res;
    }
    ll query(int x){ return query(x, 1, 0, n); }
};
```

## 20.4 2-SAT (implication graph + SCC)

```cpp
// 2n variables: x_i true = node 2i, false = node 2i+1
// add clause (a or b): addEdge(not a, b), addEdge(not b, a)
int N;
vvi adj, radj;
vector<bool> used;
vector<int> order, comp;

void dfs1(int u){
    used[u] = true;
    for(int v : adj[u]) if(!used[v]) dfs1(v);
    order.push_back(u);
}
void dfs2(int u, int c){
    used[u] = true; comp[u] = c;
    for(int v : radj[u]) if(!used[v]) dfs2(v, c);
}

bool solve2SAT(){
    used.assign(2*N, false);
    for(int i = 0; i < 2*N; i++) if(!used[i]) dfs1(i);
    used.assign(2*N, false);
    comp.assign(2*N, -1);
    int c = 0;
    for(int i = 2*N - 1; i >= 0; i--){
        int v = order[i];
        if(!used[v]) dfs2(v, c++);
    }
    for(int i = 0; i < N; i++)
        if(comp[2*i] == comp[2*i+1]) return false;  // contradiction
    return true;
}
int neg(int x){ return x ^ 1; }
```

## 20.5 Game Theory (Nim / Sprague-Grundy)

```cpp
// Nim: XOR of all pile sizes; if != 0 first player wins
int nimSum = 0;
for(int x : piles) nimSum ^= x;
bool firstWins = (nimSum != 0);

// Grundy numbers for impartial games
int grundy(int state){
    set<int> seen;
    for(int next : moves(state)) seen.insert(grundy(next));
    int g = 0;
    while(seen.count(g)) g++;
    return g;
}
```

## 20.6 Interactive Problems (flush output!)

```cpp
// ALWAYS flush after printing a query
cout << query << endl;   // endl flushes
// or:
cout << query << '\n' << flush;
// Read response:
int response; cin >> response;
// Terminate when done:
cout << "! " << answer << endl;
```

## 20.7 Centroid Decomposition (brief skeleton)

```cpp
// Find centroid, process paths through it, remove, recurse on subtrees
// O(n log n) for path queries on trees
int sz[MAXN]; bool removed[MAXN];
int getSize(int u, int p, const vvi& adj){
    sz[u] = 1;
    for(int v : adj[u]) if(v != p && !removed[v]) sz[u] += getSize(v, u, adj);
    return sz[u];
}
int getCentroid(int u, int p, int total, const vvi& adj){
    for(int v : adj[u]) if(v != p && !removed[v] && sz[v] > total/2)
        return getCentroid(v, u, total, adj);
    return u;
}
void decompose(int entry, const vvi& adj){
    int total = getSize(entry, -1, adj);
    int c = getCentroid(entry, -1, total, adj);
    // process all paths through centroid c
    removed[c] = true;
    for(int v : adj[c]) if(!removed[v]) decompose(v, adj);
}
```

---

[pagebreak]

# 21. Linear Sieve + Smallest Prime Factor (SPF)

Fast primality test + O(log n) factorization for many queries. Essential for 1400–2000 number theory problems where you factorize many numbers up to a bound.

## When to use

- You need to factorize many numbers ≤ N (e.g. N = 10^6 or 2×10^5).
- You need the smallest prime factor of every number up to N.
- Trial division (O(√n) per number) is too slow for many queries.

## Linear sieve (O(N)) — produces primes[] + spf[]

```cpp
const int MAXN = 200005;
int spf[MAXN];                 // smallest prime factor of each number
vector<int> primes;

void linearSieve(int n){
    for(int i = 2; i <= n; i++){
        if(spf[i] == 0){       // i is prime
            spf[i] = i;
            primes.push_back(i);
        }
        for(int p : primes){
            if(p > spf[i] || (ll)i * p > n) break;
            spf[i * p] = p;    // i * p's smallest prime factor is p
        }
    }
}
// Call linearSieve(MAXN - 1) once at start of main()
```

## Fast factorization using SPF — O(log n) per number

```cpp
// Returns vector of {prime, exponent}
vector<pair<int,int>> factorizeFast(int x){
    vector<pair<int,int>> factors;
    while(x > 1){
        int p = spf[x], cnt = 0;
        while(x % p == 0){ x /= p; cnt++; }
        factors.push_back({p, cnt});
    }
    return factors;
}

// Example: factorize(72) -> {2,3}, {3,2}  (72 = 2^3 * 3^2)
```

## Primality test using SPF

```cpp
bool isPrimeSPF(int x){
    if(x < 2) return false;
    return spf[x] == x;   // prime iff its smallest prime factor is itself
}
```

## Number of divisors from factorization

```cpp
// If x = p1^e1 * p2^e2 * ... then number of divisors = (e1+1)*(e2+1)*...
ll countDivisors(int x){
    ll ans = 1;
    for(auto [p, e] : factorizeFast(x)) ans *= (e + 1);
    return ans;
}
```

## Pitfalls

- `spf[i] == 0` check identifies primes; composites get `spf` set during the sieve.
- The inner loop breaks when `p > spf[i]` — this is what makes it linear (each composite marked once by its SPF).
- For numbers > MAXN, use trial division or Miller-Rabin instead.

---

[pagebreak]

# 22. Tarjan's Strongly Connected Components (SCC)

Finds SCCs in a directed graph in O(V + E) with a single DFS pass. Needed for 2-SAT, condensation graphs, and problems where cycles collapse to single nodes.

## When to use

- Directed graph problems where you need to group mutually-reaching vertices.
- 2-SAT (a variable and its negation in the same SCC = unsatisfiable).
- Condensation DAG (collapse each SCC to one node → DAG).

## Tarjan's SCC (single DFS, O(V + E))

```cpp
struct TarjanSCC {
    int n, timer = 0;
    vector<vector<int>> adj;
    vector<int> disc, low, stk;
    vector<bool> onStk;
    vector<vector<int>> sccs;
    vector<int> sccId;          // which SCC each vertex belongs to

    TarjanSCC(int n) : n(n), adj(n), disc(n, -1), low(n),
                       onStk(n, false), sccId(n, -1) {}

    void addEdge(int u, int v){ adj[u].push_back(v); }

    void dfs(int u){
        disc[u] = low[u] = timer++;
        stk.push_back(u);
        onStk[u] = true;
        for(int v : adj[u]){
            if(disc[v] == -1){
                dfs(v);
                low[u] = min(low[u], low[v]);
            } else if(onStk[v]){
                low[u] = min(low[u], disc[v]);
            }
        }
        if(disc[u] == low[u]){        // u is root of an SCC
            vector<int> scc;
            while(true){
                int v = stk.back(); stk.pop_back();
                onStk[v] = false;
                sccId[v] = (int)sccs.size();
                scc.push_back(v);
                if(v == u) break;
            }
            sccs.push_back(scc);
        }
    }

    void findSCCs(){
        for(int i = 0; i < n; i++)
            if(disc[i] == -1) dfs(i);
    }
};
```

## Usage example

```cpp
void solve(){
    int n, m; cin >> n >> m;
    TarjanSCC tarjan(n);
    for(int i = 0; i < m; i++){
        int u, v; cin >> u >> v;
        tarjan.addEdge(u, v);
    }
    tarjan.findSCCs();
    cout << "Number of SCCs: " << tarjan.sccs.size() << '\n';
}
// SCCs are output in reverse topological order.
```

## Pitfalls

- Recursion depth can hit ~10^5 on large graphs → may stack-overflow on Windows. Use iterative Tarjan or increase stack for deep graphs.
- SCCs come out in reverse topological order (first found = sink in condensation DAG).
- `onStk[v]` check is essential — distinguishes back-edges from cross-edges.

---

[pagebreak]

# 23. Manacher's Algorithm — Longest Palindromic Substring

Finds all palindromic substrings (odd and even length) centered at every position in O(n). Useful for palindrome-related string problems.

## When to use

- Longest palindromic substring.
- Count palindromic substrings.
- Check if a substring is a palindrome in O(1) after O(n) preprocessing.

## Manacher (odd + even lengths combined)

```cpp
// Returns vector pal where pal[i] = radius of palindrome
//   i even  -> centered at str[i/2] (odd-length palindrome)
//   i odd   -> centered between str[i/2] and str[i/2+1] (even-length)
// pal[i] counts characters on ONE side including center (odd) or half-length (even)
vector<int> manacher(const string& s){
    int n = (int)s.size();
    string t = "$";              // sentinels to avoid bounds checks
    for(char c : s){ t += c; t += "$"; }
    int m = (int)t.size();
    vector<int> pal(m, 0);
    int c = 0, r = 0;            // center and right edge of rightmost palindrome
    for(int i = 1; i < m - 1; i++){
        int mirr = 2 * c - i;
        if(i < r) pal[i] = min(r - i, pal[mirr]);
        while(t[i + pal[i] + 1] == t[i - pal[i] - 1]) pal[i]++;
        if(i + pal[i] > r){ c = i; r = i + pal[i]; }
    }
    return pal;
}

// Longest palindromic substring length:
int longestPalindrome(const string& s){
    auto pal = manacher(s);
    int best = 0;
    for(int i = 1; i + 1 < (int)pal.size(); i += 2){
        // odd-length palindrome centered at a character
        best = max(best, pal[i] * 2 + 1);
    }
    for(int i = 2; i + 1 < (int)pal.size(); i += 2){
        // even-length palindrome between characters
        best = max(best, pal[i] * 2);
    }
    return best;
}
```

## Pitfalls

- Sentinels (`$`) at both ends and between characters prevent bounds-checking in the expansion loop.
- `pal[i]` is the "radius" — for odd center at i, palindrome spans [i - pal[i], i + pal[i]] in the transformed string.
- Complexity O(n) because the right edge `r` only moves forward.

---

[pagebreak]

# 24. Kuhn's Algorithm — Maximum Bipartite Matching

Finds the maximum matching in a bipartite graph in O(V × E) (simple, copy-paste friendly). Good alternative when Hopcroft-Karp is overkill.

## When to use

- Bipartite graph: assign each left vertex to at most one right vertex, maximize matches.
- Problems like "assign tasks to workers", "match rows to columns".
- When V × E is small enough (V, E up to ~10^3–10^4 typically).

## Kuhn's algorithm (DFS augmenting paths, O(V × E))

```cpp
// Left part: vertices 0 .. n-1. Right part: vertices 0 .. k-1.
// g[u] = list of right-side neighbors of left vertex u.
int n, k;
vector<vector<int>> g;
vector<int> mt;          // mt[v] = left vertex matched to right vertex v (-1 if free)
vector<bool> used;

bool try_kuhn(int v){
    if(used[v]) return false;
    used[v] = true;
    for(int to : g[v]){
        if(mt[to] == -1 || try_kuhn(mt[to])){
            mt[to] = v;
            return true;
        }
    }
    return false;
}

int maxBipartiteMatching(){
    mt.assign(k, -1);
    int matching = 0;
    for(int v = 0; v < n; v++){
        used.assign(n, false);
        if(try_kuhn(v)) matching++;
    }
    return matching;
}
```

## Usage example

```cpp
void solve(){
    cin >> n >> k;
    g.assign(n, {});
    for(int u = 0; u < n; u++){
        int c; cin >> c;
        while(c--){
            int v; cin >> v; v--;   // right side 0-indexed
            g[u].push_back(v);
        }
    }
    cout << maxBipartiteMatching() << '\n';
}
```

## Pitfalls

- `used` must be reset for each left vertex (per DFS root).
- Recursion depth: deep augmenting paths can stack-overflow on large graphs; Hopcroft-Karp (BFS + DFS) is faster and safer for big cases but more code.
- Vertices on the right are indexed 0..k-1 in `mt`; left vertices 0..n-1 in `g`.

---

[pagebreak]

# 25. Eulerian Path / Circuit — Hierholzer's Algorithm

Finds a path that uses every edge exactly once (Eulerian trail/circuit) in O(E). Classic for "traverse all edges exactly once" problems.

## When to use

- "Traverse every edge exactly once" problems.
- Directed or undirected graph, check degree conditions first.

## Degree conditions

Undirected:
- Eulerian circuit: all vertices have even degree, all nonzero-degree vertices connected.
- Eulerian path: exactly 0 or 2 vertices have odd degree; all nonzero-degree vertices connected.

Directed:
- Eulerian circuit: indegree[v] == outdegree[v] for all v, strongly connected (nonzero-degree part).
- Eulerian path: one vertex has out = in + 1 (start), one has in = out + 1 (end), all others balanced.

## Hierholzer's algorithm (iterative, O(E))

```cpp
// Undirected graph: adj[u] = list of neighbors (edges removed as used)
// Returns vector of vertices forming Eulerian path, or empty if none exists.
vector<int> eulerianPath(int n, vector<vector<int>>& adj){
    // Find start vertex: odd-degree vertex if any, else any nonzero-degree vertex
    int start = -1;
    int oddCnt = 0;
    for(int i = 0; i < n; i++){
        if((int)adj[i].size() % 2 == 1){ oddCnt++; start = i; }
        else if(!adj[i].empty() && start == -1) start = i;
    }
    if(oddCnt != 0 && oddCnt != 2) return {};   // no Eulerian path

    vector<int> stack, circuit;
    stack.push_back(start);
    while(!stack.empty()){
        int v = stack.back();
        if(!adj[v].empty()){
            int to = adj[v].back();
            adj[v].pop_back();
            // remove reverse edge (undirected)
            auto& lst = adj[to];
            lst.erase(find(lst.begin(), lst.end(), v));
            stack.push_back(to);
        } else {
            circuit.push_back(v);
            stack.pop_back();
        }
    }
    reverse(circuit.begin(), circuit.end());
    return circuit;
}
```

## Usage example

```cpp
void solve(){
    int n, m; cin >> n >> m;
    vector<vector<int>> adj(n);
    for(int i = 0; i < m; i++){
        int u, v; cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    auto circuit = eulerianPath(n, adj);
    if(circuit.empty()) cout << "No Eulerian path\n";
    else{
        for(int v : circuit) cout << v << ' ';
        cout << '\n';
    }
}
```

## Pitfalls

- For undirected graphs, you must remove the reverse edge too (O(degree) with `find`+`erase`, or use edge indices for O(1)).
- The `adj` is destroyed during the algorithm — copy it if you need the original.
- Check connectivity of nonzero-degree vertices separately (Hierholzer assumes it).

---

[pagebreak]

# 26. Sweep Line — Rectangle Union & 2D Geometry

Turns a 2D geometric problem into a 1D event stream. Sorts events and maintains an active structure (Fenwick / set / map). Essential for rectangle-union and segment-intersection problems.

## When to use

- Area of union of axis-aligned rectangles.
- Count intersection points of orthogonal segments.
- Any 2D problem reducible to "sweep a line, maintain active set".

## Rectangle union area (sweep + Fenwick, O(n log n))

```cpp
// Axis-aligned rectangles: (x1, y1) bottom-left, (x2, y2) top-right.
// Returns total area of union.
struct Event {
    double x;
    int type;   // 0 = rectangle starts (left edge), 1 = ends (right edge)
    double y1, y2;
    bool operator<(const Event& o) const { return x < o.x; }
};

double rectangleUnionArea(vector<tuple<double,double,double,double>>& rects){
    vector<Event> events;
    for(auto& [x1, y1, x2, y2] : rects){
        events.push_back({x1, 0, y1, y2});
        events.push_back({x2, 1, y1, y2});
    }
    sort(events.begin(), events.end());

    // Coordinate-compress y-intervals (use map of y -> count for active heights)
    // Simpler: track active y-intervals with a map of y -> delta
    map<double,int> activeY;   // y -> net count of active intervals starting/ending
    double prevX = events[0].x;
    double area = 0;

    auto activeHeight = [&](){
        double h = 0, curY = -1e18, cnt = 0;
        for(auto& [y, delta] : activeY){
            if(cnt > 0) h += y - curY;
            cnt += delta;
            curY = y;
        }
        return h;
    };

    for(auto& e : events){
        if(!activeY.empty()){
            double width = e.x - prevX;
            area += width * activeHeight();
        }
        if(e.type == 0){
            activeY[e.y1]++; activeY[e.y2]--;
        } else {
            activeY[e.y1]--; activeY[e.y2]++;
        }
        // cleanup zero-count entries
        if(activeY[e.y1] == 0) activeY.erase(e.y1);
        if(activeY[e.y2] == 0) activeY.erase(e.y2);
        prevX = e.x;
    }
    return area;
}
```

## Pitfalls

- Event ordering matters: process all events at the same x before computing area at that x (or handle ties carefully).
- Coordinate compression is often needed for large coordinate ranges; the map-based version above handles it implicitly but is O(n log n) with larger constant.
- For segment-intersection counting, use a Fenwick tree over compressed y-coordinates as the active structure.

---

[pagebreak]

# 27. Ternary Search — Unimodal Function Optimization

Finds the minimum or maximum of a unimodal function (increases then decreases, or vice versa) in O(log(range/eps)).

## When to use

- Function f(x) is unimodal on [l, r] (single peak/valley).
- You can't solve analytically; binary search on derivative doesn't apply directly.
- Common: minimize max of two monotone functions, convex cost functions.

## Ternary search (continuous, O(log((r-l)/eps)))

```cpp
double f(double x);   // your unimodal function

double ternarySearch(double l, double r, double eps = 1e-9, bool wantMax = true){
    while(r - l > eps){
        double m1 = l + (r - l) / 3;
        double m2 = r - (r - l) / 3;
        double f1 = f(m1), f2 = f(m2);
        if(wantMax){
            if(f1 < f2) l = m1;   // max is to the right
            else        r = m2;   // max is to the left
        } else {
            if(f1 < f2) r = m2;   // min is to the left
            else        l = m1;   // min is to the right
        }
    }
    return f((l + r) / 2);
}
```

## Ternary search (integer domain)

```cpp
// f defined on integers, unimodal, find x maximizing f(x) in [l, r]
ll ternarySearchInt(ll l, ll r, function<ll(ll)> f, bool wantMax = true){
    while(r - l > 2){
        ll m1 = l + (r - l) / 3;
        ll m2 = r - (r - l) / 3;
        ll f1 = f(m1), f2 = f(m2);
        if(wantMax){
            if(f1 < f2) l = m1; else r = m2;
        } else {
            if(f1 < f2) r = m2; else l = m1;
        }
    }
    ll best = l, bestVal = f(l);
    for(ll x = l + 1; x <= r; x++){
        ll v = f(x);
        if(wantMax ? v > bestVal : v < bestVal){
            best = x; bestVal = v;
        }
    }
    return best;
}
```

## Pitfalls

- **Only works on unimodal functions.** If f has multiple local optima, ternary search gives wrong answer.
- Integer version: the final linear scan over the small remaining range (≤3 points) is essential.
- Use enough iterations / small eps; 200–300 iterations is typical for 1e-6 precision.
- If f is actually monotone, binary search is simpler and correct.

---

[pagebreak]

# 28. Chinese Remainder Theorem (CRT)

Solves systems of congruences x ≡ aᵢ (mod mᵢ). Handles both coprime and non-coprime moduli. Useful for number theory problems with modular constraints.

## When to use

- Find x satisfying multiple remainder conditions.
- Combine results from mod-prime computations.
- "Smallest x such that x % mᵢ = aᵢ for all i".

## Extended Euclid recap

```cpp
ll extGcd(ll a, ll b, ll &x, ll &y){
    if(b == 0){ x = 1; y = 0; return a; }
    ll x1, y1;
    ll g = extGcd(b, a % b, x1, y1);
    x = y1;
    y = x1 - (a / b) * y1;
    return g;
}
```

## CRT for two congruences (general, handles non-coprime)

```cpp
// Solve x ≡ a1 (mod m1), x ≡ a2 (mod m2)
// Returns {x, lcm(m1,m2)} or {-1, -1} if no solution
pair<ll,ll> crtPair(ll a1, ll m1, ll a2, ll m2){
    ll x, y;
    ll g = extGcd(m1, m2, x, y);
    if((a2 - a1) % g != 0) return {-1, -1};   // incompatible
    ll lcm = m1 / g * m2;
    ll diff = (a2 - a1) % g;                   // should be 0 here
    // x = a1 + m1 * ((a2 - a1)/g * x mod (m2/g))
    ll p = (a2 - a1) / g % (m2 / g);
    if(p < 0) p += m2 / g;
    ll res = (a1 + m1 % lcm * (p * x % (m2 / g)) % lcm) % lcm;
    if(res < 0) res += lcm;
    return {res, lcm};
}
```

## CRT for many congruences

```cpp
// Fold pairs: start with x ≡ a[0] (mod m[0]), merge with each next
pair<ll,ll> crt(vector<ll>& a, vector<ll>& m){
    ll r = a[0], M = m[0];
    for(size_t i = 1; i < a.size(); i++){
        auto [nr, nM] = crtPair(r, M, a[i], m[i]);
        if(nr == -1) return {-1, -1};   // no solution
        r = nr; M = nM;
    }
    return {r, M};
}
```

## Pitfalls

- Intermediate products can overflow `ll`; use `__int128` or `long double` for multiplication when moduli are large (~10^9+).
- Non-coprime moduli: solution exists iff aᵢ ≡ aⱼ (mod gcd(mᵢ, mⱼ)) for all pairs.
- Result is unique modulo lcm of all moduli; the smallest non-negative solution is `r % M`.

---

[pagebreak]

