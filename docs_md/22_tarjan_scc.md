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
