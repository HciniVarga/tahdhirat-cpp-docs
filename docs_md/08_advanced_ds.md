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
