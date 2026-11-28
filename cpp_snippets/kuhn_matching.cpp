// ============================================================================
// KUHN'S MAXIMUM BIPARTITE MATCHING — copy-paste ready
// O(V * E), left part 0..n-1, right part 0..k-1
// ============================================================================

#include <bits/stdc++.h>
using namespace std;

int n, k;
vector<vector<int>> g;
vector<int> mt;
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

// ============================================================================

void solve(){
    // Left: 3 workers (0,1,2). Right: 3 jobs (0,1,2).
    // Edges: worker0->job0,1 ; worker1->job1 ; worker2->job0,2
    n = 3; k = 3;
    g.assign(n, {});
    g[0] = {0, 1};
    g[1] = {1};
    g[2] = {0, 2};
    cout << "max matching = " << maxBipartiteMatching() << '\n';   // 3
}

int main(){
    ios::sync_with_stdio(false); cin.tie(nullptr);
    solve();
    return 0;
}
