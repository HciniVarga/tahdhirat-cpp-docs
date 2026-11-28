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
