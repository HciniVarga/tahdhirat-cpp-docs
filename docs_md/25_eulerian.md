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
