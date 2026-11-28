#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using vi = vector<int>;

// ============================================================================
// MAP — associative array key -> value. Copy-paste ready.
// map: ordered (red-black tree), O(log n)  |  unordered_map: hash table, O(1) avg
// ============================================================================

using map_si = map<string, int>;
using umap_si = unordered_map<string, int>;
using map_ll = map<ll, ll>;

void map_insert(){
    map_si m;
    m["key"] = 1;                        // insert or overwrite (creates if missing)
    m.insert({"key2", 2});               // insert pair
    m.insert_or_assign("key", 99);       // insert or overwrite
    m.emplace("key3", 3);                // construct in-place

    umap_si um;
    um["key"] = 1;                       // same for unordered_map
}

void map_access(){
    map_si m = {{"a", 1}, {"b", 2}};
    int val = m.at("a");                 // throws if missing (SAFE)
    auto it = m.find("a");               // iterator, or m.end() if missing
    bool exists = (m.find("a") != m.end());
    bool exists2 = m.count("a");         // 1 if present
    int val2 = m["key"];                 // default 0 if missing — CAREFUL, inserts!
    (void)val; (void)it; (void)exists; (void)exists2; (void)val2;
}

void map_delete(){
    map_si m = {{"a", 1}, {"b", 2}};
    m.erase("a");                        // erase by key
    m["b"] = 99;                         // update value
    m.clear();
}

void map_iter(){
    map_si m = {{"b", 2}, {"a", 1}};     // iterates sorted by key
    for(auto& [k, v] : m) cout << k << " = " << v << "\n";
}

void map_bounds(){
    map_si m = {{"a", 1}, {"c", 3}, {"e", 5}};
    auto it_lo = m.lower_bound("c");     // first key >= "c"
    auto it_hi = m.upper_bound("c");     // first key > "c"
    auto [fk, fv] = *m.begin();          // smallest key
    auto [lk, lv] = *m.rbegin();         // largest key
    (void)it_lo; (void)it_hi; (void)fk; (void)fv; (void)lk; (void)lv;
}

// ---------- example: frequency counting ----------
void freqDemo(){
    string s = "banana";
    map<char,int> f;
    for(char c : s) f[c]++;
    cout << f['a'] << "\n";              // 3
}

// ---------- example: coordinate compression ----------
void compressDemo(){
    vi a = {100, 5, 100, 7, 5};
    vi b = a;
    sort(b.begin(), b.end());
    b.erase(unique(b.begin(), b.end()), b.end());
    map<int,int> comp;
    for(int i = 0; i < (int)b.size(); i++) comp[b[i]] = i;
    for(int x : a) cout << comp[x] << " "; // 2 0 2 1 0
    cout << "\n";
}

// ============================================================================

void solve(){
    map_insert(); map_access(); map_delete(); map_iter(); map_bounds();
    freqDemo(); compressDemo();
}

int main(){
    ios::sync_with_stdio(false); cin.tie(nullptr);
    solve();
    return 0;
}
