// ============================================================================
// GRAPH BASICS — adjacency list, BFS, DFS, cycle detection (undirected)
// Copy-paste ready. Nodes 0-indexed.
// ============================================================================

#include <bits/stdc++.h>
using namespace std;
using vi = vector<int>;
using vvi = vector<vector<int>>;

// adjacency list: adj[u] = list of neighbors
vvi adj; int n;

void addEdge(int u, int v, bool directed = false){
    adj[u].push_back(v);
    if(!directed) adj[v].push_back(u);
}

// ---------------- BFS ----------------
vector<int> bfs(int start){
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
    return dist;   // dist[v] = shortest distance from start, -1 if unreachable
}

// ---------------- DFS (recursive) ----------------
vector<bool> vis;
vector<int> order;
void dfs(int u){
    vis[u] = true;
    order.push_back(u);
    for(int v : adj[u]) if(!vis[v]) dfs(v);
}

// ---------------- DFS iterative (avoid stack overflow) ----------------
vector<int> dfsIter(int start){
    vector<int> dist(n, -1); // here used as visited marker
    stack<int> st;
    st.push(start); dist[start] = 0;
    vector<int> ord;
    while(!st.empty()){
        int u = st.top(); st.pop();
        if(dist[u] < 0){ dist[u] = 0; } // mark visited
        // simpler: use separate vis array
        ord.push_back(u);
        for(int v : adj[u]) if(dist[v] == -1){
            dist[v] = 0; st.push(v);
        }
    }
    return ord;
}

// ---------------- cycle detection (undirected) ----------------
bool hasCycleUndirected(int u, int parent){
    vis[u] = true;
    for(int v : adj[u]){
        if(!vis[v]){
            if(hasCycleUndirected(v, u)) return true;
        } else if(v != parent){
            return true; // back-edge -> cycle
        }
    }
    return false;
}

// ============================================================================

void solve(){
    n = 5;
    adj.assign(n, {});
    addEdge(0,1); addEdge(1,2); addEdge(2,3); addEdge(3,4);
    auto d = bfs(0);
    cout << "dist from 0 to 4 = " << d[4] << "\n";  // 4
    vis.assign(n, false);
    dfs(0);
    cout << "dfs order size = " << order.size() << "\n"; // 5
}

int main(){
    ios::sync_with_stdio(false); cin.tie(nullptr);
    solve();
    return 0;
}
