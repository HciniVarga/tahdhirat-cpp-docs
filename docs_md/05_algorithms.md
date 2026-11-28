# 5. Algorithms: sort, search, count, transform

All need `<algorithm>` (inside `bits/stdc++.h`). Sorting first is required for binary search.

## 5.1 Sorting

```cpp
sort(v.begin(), v.end());                          // ascending O(n log n)
sort(v.begin(), v.end(), greater<int>());          // descending
sort(v.begin(), v.end(), [](int a, int b){         // custom comparator
    return a > b;
});
stable_sort(v.begin(), v.end());                   // keeps relative order of equal elements
partial_sort(v.begin(), v.begin()+k, v.end());     // first k elements sorted
```

### Sort vector of pairs / custom struct

```cpp
vector<pair<int,int>> vp = {{2,5},{1,3},{2,4}};
sort(vp.begin(), vp.end());                        // by first, then second
sort(vp.begin(), vp.end(), [](const pii& x, const pii& y){
    return x.second < y.second;                    // by second only
});

// struct with custom sort
struct Item { int w, v; };
vector<Item> items;
sort(items.begin(), items.end(), [](const Item& a, const Item& b){
    return a.w < b.w;                              // sort by weight
});
```

## 5.2 Min / Max / Clamp

```cpp
int mn = min(a, b);
int mx = max(a, b);
int mn3 = min({a, b, c});                          // min of initializer list
int mx3 = max({a, b, c});
int cl = clamp(val, lo, hi);                       // val constrained to [lo, hi] (C++17)
auto [mnIt, mxIt] = minmax_element(v.begin(), v.end()); // iterators to min & max
int mnVal = *min_element(v.begin(), v.end());
int mxVal = *max_element(v.begin(), v.end());
```

## 5.3 Reverse / Rotate / Shuffle

```cpp
reverse(v.begin(), v.end());                       // reverse order
rotate(v.begin(), v.begin()+k, v.end());           // rotate left by k
// shuffle(v.begin(), v.end(), rng);              // need mt19937 rng(seed)
```

## 5.4 Permutations

```cpp
sort(v.begin(), v.end());                          // MUST start sorted
do {
    // process permutation v
} while(next_permutation(v.begin(), v.end()));
// prev_permutation for previous
```

## 5.5 Binary search (SORTED range required)

```cpp
bool found = binary_search(v.begin(), v.end(), x);       // x present?
auto lb = lower_bound(v.begin(), v.end(), x);            // first element >= x
auto ub = upper_bound(v.begin(), v.end(), x);            // first element > x
int idx_lb = (int)(lb - v.begin());                      // index
int count_eq = (int)(ub - lb);                           // elements == x
```

## 5.6 Count / Find

```cpp
int c = count(v.begin(), v.end(), x);            // occurrences of x
int c2 = count_if(v.begin(), v.end(), pred);     // count matching predicate
auto it = find(v.begin(), v.end(), x);           // first x or end()
auto it2 = find_if(v.begin(), v.end(), pred);    // first matching predicate
```

## 5.7 Accumulate (SUM — overflow trap)

```cpp
ll sum = accumulate(v.begin(), v.end(), 0LL);    // ALWAYS 0LL for long long!
// using 0 (int) causes overflow if sum > 2^31
```

## 5.8 Transform / Fill / Generate

```cpp
transform(v.begin(), v.end(), v.begin(), [](int x){ return x*2; }); // in-place
fill(v.begin(), v.end(), val);                   // all = val
fill_n(v.begin(), n, val);                       // first n = val
generate(v.begin(), v.end(), rng);               // fill via generator function
```

## 5.9 Unique / deduplicate (sorted only)

```cpp
sort(v.begin(), v.end());
v.erase(unique(v.begin(), v.end()), v.end());    // remove consecutive duplicates
```

## 5.10 Nth element (O(n) selection)

```cpp
nth_element(v.begin(), v.begin()+k, v.end());    // v[k] is k-th smallest
```

## 5.11 Example: read, sort, dedup, print

```cpp
int n; cin >> n;
vi v(n);
for(int& x : v) cin >> x;
sort(v.begin(), v.end());
v.erase(unique(v.begin(), v.end()), v.end());
for(int x : v) cout << x << ' ';
cout << '\n';
```

## 5.12 Other useful algorithms (<algorithm> / <numeric>)

```cpp
partial_sum(v.begin(), v.end(), out.begin());       // prefix sums into out
adjacent_find(v.begin(), v.end());                   // first equal adjacent pair
lexicographical_compare(a.begin(), a.end(), b.begin(), b.end()); // a < b lexicographically
set_union(a.begin(), a.end(), b.begin(), b.end(), out);   // sorted set ops → output iterator
set_intersection(a.begin(), a.end(), b.begin(), b.end(), out);
set_difference(a.begin(), a.end(), b.begin(), b.end(), out);
set_symmetric_difference(a.begin(), a.end(), b.begin(), b.end(), out);
includes(a.begin(), a.end(), b.begin(), b.end());    // is b a subset of a (sorted)?
partition(v.begin(), v.end(), pred);                 // rearrange so pred-true first
stable_partition(v.begin(), v.end(), pred);          // stable version
merge(a.begin(), a.end(), b.begin(), b.end(), out);  // merge two sorted ranges
inplace_merge(v.begin(), mid, v.end());              // merge two adjacent sorted ranges
next_permutation(v.begin(), v.end());                // next lexicographic permutation
prev_permutation(v.begin(), v.end());                // previous
```

---
