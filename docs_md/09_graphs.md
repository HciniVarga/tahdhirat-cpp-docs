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
