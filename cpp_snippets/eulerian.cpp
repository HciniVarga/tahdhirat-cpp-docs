// ============================================================================
// EULERIAN PATH / CIRCUIT (Hierholzer) — copy-paste ready
// Undirected graph, O(E)
// ============================================================================

#include <bits/stdc++.h>
using namespace std;

vector<int> eulerianPath(int n, vector<vector<int>>& adj){
    int start = -1, oddCnt = 0;
    for(int i = 0; i < n; i++){
        if((int)adj[i].size() % 2 == 1){ oddCnt++; start = i; }
        else if(!adj[i].empty() && start == -1) start = i;
    }
    if(oddCnt != 0 && oddCnt != 2) return {};

    vector<int> st, circuit;
    st.push_back(start);
    while(!st.empty()){
        int v = st.back();
        if(!adj[v].empty()){
            int to = adj[v].back();
            adj[v].pop_back();
            auto& lst = adj[to];
            lst.erase(find(lst.begin(), lst.end(), v));
            st.push_back(to);
        } else {
            circuit.push_back(v);
            st.pop_back();
        }
    }
    reverse(circuit.begin(), circuit.end());
    return circuit;
}

// ============================================================================

void solve(){
    int n = 3, m = 3;
    vector<vector<int>> adj(n);
    adj[0] = {1, 2};
    adj[1] = {0, 2};
    adj[2] = {0, 1};   // triangle: all degrees even -> Eulerian circuit
    auto circ = eulerianPath(n, adj);
    if(circ.empty()) cout << "No Eulerian path\n";
    else{
        for(int v : circ) cout << v << ' ';
        cout << '\n';
    }
}

int main(){
    ios::sync_with_stdio(false); cin.tie(nullptr);
    solve();
    return 0;
}
