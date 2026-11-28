# 7. Containers: stack, queue, deque, priority_queue, pair, tuple

## 7.1 Pair

```cpp
using pii = pair<int,int>;
using pll = pair<ll,ll>;

pii p1(3, 5);              // pair(3, 5)
pii p2 = {3, 5};
int a = p1.first;          // 3
int b = p1.second;         // 5

vector<pii> vp = {{2,5},{1,3},{2,4}};
sort(vp.begin(), vp.end());            // by first then second
sort(vp.begin(), vp.end(), [](const pii& x, const pii& y){
    return x.second < y.second;        // by second
});
```

## 7.2 Tuple

```cpp
#include <tuple>   // in bits/stdc++.h
using tiii = tuple<int,int,int>;
tiii t(1, 2, 3);
int x = get<0>(t);           // 1
auto [a, b, c] = t;          // structured binding C++17
```

## 7.3 Stack (LIFO)

```cpp
stack<int> st;
st.push(5); st.push(3);
st.top();                    // 3
st.pop();
st.empty(); st.size();
```

## 7.4 Queue (FIFO) — for BFS

```cpp
queue<int> q;
q.push(5); q.push(3);
q.front();                   // 5
q.back();                    // 3
q.pop();
q.empty(); q.size();
```

## 7.5 Deque (double-ended)

```cpp
deque<int> dq;
dq.push_back(5); dq.push_front(3);   // add both ends
dq.pop_back(); dq.pop_front();       // remove both ends
dq.front(); dq.back();
dq[0];                               // random access O(1)
```

## 7.6 Priority Queue (heap)

```cpp
// MAX-heap: largest on top (default)
priority_queue<int> pq;
pq.push(5); pq.push(3); pq.push(7);
pq.top();                    // 7
pq.pop();

// MIN-heap: smallest on top (Dijkstra)
priority_queue<int, vector<int>, greater<int>> pqMin;
pqMin.top();                 // smallest

// Pairs: sorts by first, then second
priority_queue<pii> pqp;

// Min-heap of pairs: (dist, node) for Dijkstra
priority_queue<pii, vector<pii>, greater<pii>> pq;
pq.push({0, 1});
auto [d, u] = pq.top(); pq.pop();
```

## 7.7 Example: BFS with queue

```cpp
void bfs(int start, const vvi& adj){
    int n = (int)adj.size();
    vector<bool> vis(n, false);
    queue<int> q;
    q.push(start); vis[start] = true;
    while(!q.empty()){
        int u = q.front(); q.pop();
        for(int v : adj[u]) if(!vis[v]){ vis[v] = true; q.push(v); }
    }
}
```

## 7.8 Example: Dijkstra with priority_queue

```cpp
void dijkstra(int start, const vector<vpii>& adj){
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
}
```

---
