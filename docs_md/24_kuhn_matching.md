# 24. Kuhn's Algorithm — Maximum Bipartite Matching

Finds the maximum matching in a bipartite graph in O(V × E) (simple, copy-paste friendly). Good alternative when Hopcroft-Karp is overkill.

## When to use

- Bipartite graph: assign each left vertex to at most one right vertex, maximize matches.
- Problems like "assign tasks to workers", "match rows to columns".
- When V × E is small enough (V, E up to ~10^3–10^4 typically).

## Kuhn's algorithm (DFS augmenting paths, O(V × E))

```cpp
// Left part: vertices 0 .. n-1. Right part: vertices 0 .. k-1.
// g[u] = list of right-side neighbors of left vertex u.
int n, k;
vector<vector<int>> g;
vector<int> mt;          // mt[v] = left vertex matched to right vertex v (-1 if free)
vector<bool> used;

bool try_kuhn(int v){
    if(used[v]) return false;
    used[v] = true;
    for(int to : g[v]){
        if(mt[to] == -1 || try_kuhn(mt[to])){
            mt[to] = v;
            return true;
        }
    }
    return false;
}

int maxBipartiteMatching(){
    mt.assign(k, -1);
    int matching = 0;
    for(int v = 0; v < n; v++){
        used.assign(n, false);
        if(try_kuhn(v)) matching++;
    }
    return matching;
}
```

## Usage example

```cpp
void solve(){
    cin >> n >> k;
    g.assign(n, {});
    for(int u = 0; u < n; u++){
        int c; cin >> c;
        while(c--){
            int v; cin >> v; v--;   // right side 0-indexed
            g[u].push_back(v);
        }
    }
    cout << maxBipartiteMatching() << '\n';
}
```

## Pitfalls

- `used` must be reset for each left vertex (per DFS root).
- Recursion depth: deep augmenting paths can stack-overflow on large graphs; Hopcroft-Karp (BFS + DFS) is faster and safer for big cases but more code.
- Vertices on the right are indexed 0..k-1 in `mt`; left vertices 0..n-1 in `g`.

---
