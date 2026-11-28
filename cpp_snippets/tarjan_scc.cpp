// ============================================================================
// TARJAN'S SCC — copy-paste ready
// Strongly Connected Components in O(V + E), single DFS
// ============================================================================

#include <bits/stdc++.h>
using namespace std;

struct TarjanSCC {
    int n, timer = 0;
    vector<vector<int>> adj;
    vector<int> disc, low, stk, sccId;
    vector<bool> onStk;
    vector<vector<int>> sccs;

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
        if(disc[u] == low[u]){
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

// ============================================================================

void solve(){
    int n = 5, m = 5;
    TarjanSCC tarjan(n);
    tarjan.addEdge(0, 1);
    tarjan.addEdge(1, 2);
    tarjan.addEdge(2, 0);   // 0-1-2 form an SCC
    tarjan.addEdge(2, 3);
    tarjan.addEdge(3, 4);   // 3 -> 4 separate
    tarjan.findSCCs();
    cout << "SCCs: " << tarjan.sccs.size() << '\n';
    for(auto& scc : tarjan.sccs){
        for(int v : scc) cout << v << ' ';
        cout << '|';
    }
    cout << '\n';
    cout << "sccId[0]= " << tarjan.sccId[0] << " sccId[2]= " << tarjan.sccId[2] << '\n';
}

int main(){
    ios::sync_with_stdio(false); cin.tie(nullptr);
    solve();
    return 0;
}
