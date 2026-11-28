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
