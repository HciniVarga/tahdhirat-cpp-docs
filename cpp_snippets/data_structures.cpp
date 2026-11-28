// ============================================================================
// ADVANCED DATA STRUCTURES — Fenwick (BIT), Segment Tree (sum), DSU
// Copy-paste ready. All 1-indexed internally where noted.
// ============================================================================

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// ---------------- FENWICK TREE / Binary Indexed Tree (BIT) ----------------
// Point update + prefix sum. 1-indexed. O(log n)
struct Fenwick {
    int n;
    vector<ll> bit;
    Fenwick(int n_) : n(n_), bit(n_ + 1, 0) {}
    // add val to index i (1-indexed)
    void add(int i, ll val){
        for(; i <= n; i += i & (-i)) bit[i] += val;
    }
    // prefix sum [1..i]
    ll query(int i){
        ll s = 0;
        for(; i > 0; i -= i & (-i)) s += bit[i];
        return s;
    }
    // range sum [l..r]
    ll range(int l, int r){ return query(r) - query(l - 1); }
};

// ---------------- SEGMENT TREE (range sum, point update) ----------------
// 0-indexed interface, iterative. O(log n)
struct SegTree {
    int n;
    vector<ll> t;
    SegTree(int n_) : n(n_), t(2 * n_, 0) {}
    void build(const vector<ll>& a){
        for(int i = 0; i < n; i++) t[n + i] = a[i];
        for(int i = n - 1; i > 0; i--) t[i] = t[2*i] + t[2*i+1];
    }
    // set index p (0-indexed) to value
    void set(int p, ll val){
        for(t[p + n] = val, p = (p + n) / 2; p > 0; p /= 2)
            t[p] = t[2*p] + t[2*p+1];
    }
    // range sum [l, r)  (half-open)
    ll query(int l, int r){
        ll res = 0;
        for(l += n, r += n; l < r; l >>= 1, r >>= 1){
            if(l & 1) res += t[l++];
            if(r & 1) res += t[--r];
        }
        return res;
    }
};

// ---------------- DSU / Union-Find ----------------
// with path compression + union by size. O(alpha(n))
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

// ============================================================================

void solve(){
    // Fenwick demo
    Fenwick fw(5);
    fw.add(2, 10); fw.add(4, 5);
    cout << "fenwick [1..4] = " << fw.query(4) << "\n";  // 15

    // SegTree demo
    vector<ll> a = {1,2,3,4,5};
    SegTree st(5);
    st.build(a);
    cout << "seg [1..3) = " << st.query(1, 3) << "\n";   // 2+3=5

    // DSU demo
    DSU dsu(5);
    dsu.unite(0, 1);
    dsu.unite(1, 2);
    cout << "dsu same(0,2) = " << dsu.same(0, 2) << "\n"; // 1
    cout << "dsu size(0) = " << dsu.size(0) << "\n";       // 3
}

int main(){
    ios::sync_with_stdio(false); cin.tie(nullptr);
    solve();
    return 0;
}
