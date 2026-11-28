# 2. Vector (complete reference)

Vector = dynamic array. Most-used container in CP.

## 2.1 Creation

```cpp
vi v;                              // empty
vi v2(5);                          // 5 zeros
vi v3(5, 7);                       // 5 elements all = 7
vi v4 = {1, 2, 3, 4, 5};           // initializer list
vi v5(v3);                         // copy
vi v6(begin(v3), end(v3));         // range copy
vi v7(10, -1);                     // 10 elements all -1 (great for grids)
```

## 2.2 Access (O(1))

```cpp
int n = (int)v.size();             // cast to int to avoid sign warnings
bool empty = v.empty();
int x = v[i];                      // i-th element, NO bounds check (fastest)
int x2 = v.at(i);                  // WITH bounds check (throws if bad)
int first = v.front();             // v[0]
int last  = v.back();              // v[size-1]
int* p = v.data();                 // raw pointer
```

## 2.3 Modification

```cpp
v.push_back(x);                    // add at end (amortized O(1))
v.pop_back();                      // remove last
v.insert(v.begin() + pos, x);      // insert at index pos (O(n))
v.insert(v.begin() + pos, {1,2,3});// insert multiple
v.erase(v.begin() + pos);          // erase at index pos (O(n))
v.erase(v.begin()+lo, v.begin()+hi); // erase range [lo,hi)
v.clear();                         // remove all
v.resize(n);                       // size n (add 0s or truncate)
v.resize(n, val);                  // size n, new = val
v.assign(10, 5);                   // replace: 10 elements all = 5
v.swap(v2);                        // swap contents (O(1))
```

## 2.4 Capacity

```cpp
v.capacity();                      // allocated space (>= size)
v.reserve(100);                    // pre-allocate (avoids reallocations — big speed win)
v.shrink_to_fit();                 // capacity = size
```

## 2.5 2D vector (grid / matrix)

```cpp
int n = 3, m = 4;
vvi grid(n, vi(m));                // n x m, all 0
vvi grid2(n, vi(m, -1));           // all -1
grid[i][j];                        // cell (i, j)
// flatten for speed: vi flat(n * m); access flat[i * m + j];
```

## 2.6 Algorithms on vector (need <algorithm>)

```cpp
sort(v.begin(), v.end());                          // ascending
sort(v.begin(), v.end(), greater<int>());          // descending
sort(v.begin(), v.end(), [](int a, int b){ return a > b; }); // custom
reverse(v.begin(), v.end());                       // reverse order
int mn = *min_element(v.begin(), v.end());         // min value
int mx = *max_element(v.begin(), v.end());         // max value
ll sum = accumulate(v.begin(), v.end(), 0LL);      // SUM — ALWAYS 0LL!
int c  = count(v.begin(), v.end(), x);             // occurrences of x
auto it = find(v.begin(), v.end(), x);             // first x or end()
transform(v.begin(), v.end(), v.begin(), [](int x){ return x*2; }); // x2 each
fill(v.begin(), v.end(), val);                     // all = val
generate(v.begin(), v.end(), rng);                 // fill via generator
```

## 2.7 Binary search (vector MUST be sorted first)

```cpp
sort(v.begin(), v.end());
bool found = binary_search(v.begin(), v.end(), x);     // x present?
auto lb = lower_bound(v.begin(), v.end(), x);          // first >= x
auto ub = upper_bound(v.begin(), v.end(), x);          // first > x
int idx   = (int)(lb - v.begin());                     // index
int count_eq = (int)(ub - lb);                         // elements == x
```

## 2.8 Remove duplicates (sorted only)

```cpp
sort(v.begin(), v.end());
v.erase(unique(v.begin(), v.end()), v.end());   // true dedup
```

## 2.9 Example: read n ints into vector

```cpp
int n;
cin >> n;
vi a(n);
for(int i = 0; i < n; i++) cin >> a[i];
// or:
vi a;
int x;
while(cin >> x) a.push_back(x);   // read until EOF
```

---
