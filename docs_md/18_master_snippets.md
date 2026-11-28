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
