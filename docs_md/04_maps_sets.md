# 4. Map & Set (ordered + hash)

## 4.1 Map — key -> value

`map` = ordered (red-black tree), O(log n).  `unordered_map` = hash table, O(1) average.

### Creation & insertion

```cpp
map<string,int> m;
m["key"] = value;                        // insert OR overwrite (CREATES if missing!)
m.insert({"key", value});                // insert pair (no overwrite if exists)
m.insert_or_assign("key", value);        // insert or overwrite
m.emplace("key", value);                 // construct in-place

unordered_map<string,int> um;
um["key"] = value;                       // same for hash map
```

### Access (ATTENTION — m[] creates!)

```cpp
int val = m.at("key");                   // value, throws if missing (SAFE — use this)
auto it = m.find("key");                 // iterator, or m.end() if missing
bool exists = (m.find("key") != m.end());
bool exists2 = m.count("key");           // 1 if present, 0 otherwise
int val2 = m["key"];                     // default 0 if missing — CREATES entry (PIEGE!)
```

### Modification / deletion

```cpp
m.erase("key");                          // erase by key (returns 0 or 1)
m.erase(it);                             // erase by iterator
m.clear();                               // remove all
m["key"] = newval;                       // update value
```

### Iteration (map iterates sorted by key)

```cpp
for(auto& [k, v] : m) cout << k << " = " << v << '\n';   // C++17 structured binding
for(auto it = m.begin(); it != m.end(); ++it){ ... }
```

### Ordered-map specific

```cpp
auto it_lo = m.lower_bound("k");         // first key >= "k"
auto it_hi = m.upper_bound("k");         // first key > "k"
auto [fk, fv] = *m.begin();              // smallest key
auto [lk, lv] = *m.rbegin();             // largest key
```

### Example: frequency counting

```cpp
string s = "banana";
map<char,int> f;
for(char c : s) f[c]++;                  // f['a']=3, f['b']=1, f['n']=2
cout << f['a'];                          // 3
```

### Example: coordinate compression

```cpp
vi a = {100, 5, 100, 7, 5};
vi b = a;
sort(b.begin(), b.end());
b.erase(unique(b.begin(), b.end()), b.end());
map<int,int> comp;
for(int i = 0; i < (int)b.size(); i++) comp[b[i]] = i;
for(int x : a) cout << comp[x] << ' ';   // 2 0 2 1 0
```

---

## 4.2 Set — unique elements

`set` = ordered, O(log n). `unordered_set` = hash, O(1) average.
**No `operator[]` or `at()`** — use `find` / `count`.

```cpp
set<int> s;
s.insert(5);                             // ignored if already present
bool present = (s.find(x) != s.end());
bool present2 = s.count(x);              // 1 if present
s.erase(2);                              // erase value x
s.clear();
for(int x : s) cout << x << ' ';         // ascending order
for(auto it = s.rbegin(); it != s.rend(); ++it) cout << *it << ' '; // descending

// ordered-set specific:
auto it_lo = s.lower_bound(x);           // first >= x
auto it_hi = s.upper_bound(x);           // first > x
int smallest = *s.begin();               // minimum
int largest  = *s.rbegin();              // maximum
```

### Example: distinct count

```cpp
vi a = {1, 2, 2, 3, 1, 4};
set<int> s(a.begin(), a.end());
cout << s.size();                        // 4
```

### Example: check duplicates

```cpp
bool hasDuplicates(const vi& a){
    set<int> s(a.begin(), a.end());
    return s.size() != a.size();
}
```

---

## 4.3 Multiset (sorted, allows duplicates)

`multiset` = `set` but allows duplicate values. Keeps elements sorted. O(log n) per op.
**Critical trap:** `ms.erase(x)` erases ALL copies of `x`. To erase ONE copy, use `ms.erase(ms.find(x))`.

### Creation & insertion

```cpp
multiset<int> ms;
ms.insert(5); ms.insert(5); ms.insert(3);   // {3, 5, 5}
ms.count(5);                                // 2 (number of copies of 5)
```

### Access / membership (same as set)

```cpp
bool present = (ms.find(x) != ms.end());    // x present?
int copies = ms.count(x);                   // how many copies of x
auto it_lo = ms.lower_bound(x);             // first element >= x
auto it_hi = ms.upper_bound(x);             // first element > x
int smallest = *ms.begin();                 // minimum
int largest  = *ms.rbegin();                // maximum
for(int x : ms) cout << x << ' ';           // ascending, duplicates included
```

### Deletion (THE TRAP)

```cpp
ms.erase(5);                // erases ALL copies of 5  — usually NOT what you want
auto it = ms.find(5);
if(it != ms.end()) ms.erase(it);   // erases ONE copy of 5  — USE THIS
ms.erase(it_lo, it_hi);            // erases range [it_lo, it_hi)
ms.clear();
```

### Example: sliding window with duplicates

```cpp
// Maintain a sliding window of values, query max/min, handle duplicates
multiset<int> window;
for(int i = 0; i < n; i++){
    window.insert(a[i]);
    if(i >= k) window.erase(window.find(a[i - k]));   // remove ONE outgoing value
    if(i >= k - 1){
        int mx = *window.rbegin();   // window maximum
        int mn = *window.begin();    // window minimum
    }
}
```

### Example: find second greater element

```cpp
multiset<int> ms;
int secondGreater(int x){
    auto it = ms.upper_bound(x);     // first element > x
    if(it == ms.end()) return -1;
    it = ms.upper_bound(*it);        // second element > x
    if(it == ms.end()) return -1;
    return *it;
}
```

### multimap (key -> multiple values)

```cpp
multimap<int,int> mm;
mm.insert({2, 10}); mm.insert({2, 20});   // key 2 maps to both 10 and 20
auto range = mm.equal_range(2);           // {first, one-past-last} for key 2
for(auto it = range.first; it != range.second; ++it)
    cout << it->second << ' ';            // 10 20
```

---
