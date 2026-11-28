#include <bits/stdc++.h>
using namespace std;
using vi = vector<int>;

// ============================================================================
// SET — unique sorted elements. Copy-paste ready.
// set: ordered (O(log n))  |  unordered_set: hash (O(1) avg)
// ============================================================================

using set_i = set<int>;
using uset_i = unordered_set<int>;

void set_create(){
    set_i s;
    uset_i us;
    set_i s2 = {1, 2, 3};
}

void set_insert(){
    set_i s;
    s.insert(5);                         // ignored if already present
}

void set_access(){
    set_i s = {1, 2, 3};
    int x = 2;
    bool present = (s.find(x) != s.end());
    bool present2 = s.count(x);
    (void)present; (void)present2;
}

void set_delete(){
    set_i s = {1, 2, 3};
    s.erase(2);
    s.clear();
}

void set_iter(){
    set_i s = {3, 1, 2};
    for(int x : s) cout << x << " ";     // 1 2 3 ascending
    cout << "\n";
    for(auto it = s.rbegin(); it != s.rend(); ++it) cout << *it << " "; // 3 2 1
    cout << "\n";
}

void set_bounds(){
    set_i s = {1, 3, 5, 7};
    int x = 4;
    auto it_lo = s.lower_bound(x);       // first >= x  -> 5
    auto it_hi = s.upper_bound(x);       // first > x   -> 5
    int smallest = *s.begin();           // 1
    int largest  = *s.rbegin();          // 7
    (void)it_lo; (void)it_hi; (void)smallest; (void)largest;
}

void distinctDemo(){
    vi a = {1, 2, 2, 3, 1, 4};
    set_i s(a.begin(), a.end());
    cout << s.size() << "\n";            // 4
}

bool hasDuplicates(const vi& a){
    set_i s(a.begin(), a.end());
    return s.size() != a.size();
}

// ============================================================================

void solve(){
    set_create(); set_insert(); set_access(); set_delete(); set_iter(); set_bounds();
    distinctDemo();
    cout << hasDuplicates({1,2,3,1}) << "\n"; // 1 (true)
}

int main(){
    ios::sync_with_stdio(false); cin.tie(nullptr);
    solve();
    return 0;
}
