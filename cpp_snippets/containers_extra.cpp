#include <bits/stdc++.h>
using namespace std;
using pii = pair<int,int>;
using vi = vector<int>;
using vvi = vector<vector<int>>;

// ============================================================================
// EXTRA CONTAINERS — priority_queue, stack, queue, deque, pair, tuple
// ============================================================================

void demo_pair(){
    pii p1(3, 5); int a = p1.first, b = p1.second;
    vector<pii> vp = {{2,5},{1,3},{2,4}};
    sort(vp.begin(), vp.end());
    sort(vp.begin(), vp.end(), [](const pii& x, const pii& y){
        return x.second < y.second;
    });
}

void demo_tuple(){
    tuple<int,int,int> t(1, 2, 3);
    int x = get<0>(t);
    auto [a, b, c] = t;
    (void)x; (void)a; (void)b; (void)c;
}

void demo_stack(){
    stack<int> st;
    st.push(5); st.push(3);
    st.top(); st.pop();
    st.empty(); st.size();
}

void demo_queue(){
    queue<int> q;
    q.push(5); q.push(3);
    q.front(); q.back();
    q.pop();
    q.empty(); q.size();
}

void demo_deque(){
    deque<int> dq;
    dq.push_back(5); dq.push_front(3);
    dq.pop_back(); dq.pop_front();
    dq.front(); dq.back();
    dq[0];
}

void demo_pq(){
    priority_queue<int> pq;              // max-heap: largest on top
    pq.push(5); pq.push(3); pq.push(7);
    pq.top();                            // 7
    pq.pop();
    priority_queue<int, vector<int>, greater<int>> pqMin; // min-heap
    priority_queue<pii> pqp;             // pairs sorted by first then second
}

void bfsDemo(int start, const vvi& adj){
    int n = (int)adj.size();
    vector<bool> vis(n, false);
    queue<int> q;
    q.push(start); vis[start] = true;
    while(!q.empty()){
        int u = q.front(); q.pop();
        for(int v : adj[u]) if(!vis[v]){ vis[v] = true; q.push(v); }
    }
}

void pqDemo(){
    priority_queue<pii, vector<pii>, greater<pii>> pq; // (dist,node) min-heap
    pq.push({0, 1});
    while(!pq.empty()){
        auto [d, u] = pq.top(); pq.pop();
    }
}

// ============================================================================

void solve(){
    demo_pair(); demo_tuple(); demo_stack(); demo_queue(); demo_deque(); demo_pq();

    stack<int> st;
    st.push(1); st.push(2);
    cout << st.top() << "\n"; st.pop(); cout << st.top() << "\n";

    priority_queue<int> pq;
    pq.push(5); pq.push(1); pq.push(10);
    cout << pq.top() << "\n";            // 10
}

int main(){
    ios::sync_with_stdio(false); cin.tie(nullptr);
    solve();
    return 0;
}
