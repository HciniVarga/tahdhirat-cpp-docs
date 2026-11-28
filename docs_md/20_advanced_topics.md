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
