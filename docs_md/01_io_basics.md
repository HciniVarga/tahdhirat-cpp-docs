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
