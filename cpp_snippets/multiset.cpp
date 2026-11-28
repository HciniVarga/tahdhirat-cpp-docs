// ============================================================================
// MULTISET — copy-paste ready (dedicated snippet)
// Sorted container allowing duplicates; O(log n) per op
// TRAP: ms.erase(x) removes ALL copies of x
// ============================================================================

#include <bits/stdc++.h>
using namespace std;

// Sliding window max/min with duplicates using multiset
void slidingWindowExtremes(const vector<int>& a, int k){
    multiset<int> window;
    for(int i = 0; i < (int)a.size(); i++){
        window.insert(a[i]);
        if(i >= k) window.erase(window.find(a[i - k]));   // erase ONE copy
        if(i >= k - 1){
            int mx = *window.rbegin();
            int mn = *window.begin();
            cout << "window[" << i - k + 1 << ".." << i << "] min=" << mn << " max=" << mx << '\n';
        }
    }
}

// Second greater element using multiset
int secondGreater(multiset<int>& ms, int x){
    auto it = ms.upper_bound(x);
    if(it == ms.end()) return -1;
    it = ms.upper_bound(*it);
    if(it == ms.end()) return -1;
    return *it;
}

// ============================================================================

void solve(){
    vector<int> a = {1, 3, 2, 5, 4};
    int k = 3;
    slidingWindowExtremes(a, k);

    multiset<int> ms = {1, 3, 5, 7, 9};
    cout << "secondGreater(3) = " << secondGreater(ms, 3) << '\n';   // 7
    cout << "secondGreater(9) = " << secondGreater(ms, 9) << '\n';   // -1
}

int main(){
    ios::sync_with_stdio(false); cin.tie(nullptr);
    solve();
    return 0;
}
