// ============================================================================
// VECTOR — dynamic array. Copy-paste the functions you need.
// Header: #include <vector> (already in bits/stdc++.h)
// ============================================================================

using vi = vector<int>;
using vll = vector<long long>;
using vvi = vector<vector<int>>;
using vd = vector<double>;

// ---------- creation ----------
vi v;                                    // empty
vi v2(5);                                // 5 zero-ints
vi v3(5, 7);                             // 5 ints all = 7
vi v4 = {1,2,3,4,5};                     // initializer list
vi v5(v3);                               // copy
vi v6(begin(v3), end(v3));               // range copy

// ---------- size / access ----------
int n = v.size();                        // number of elements
bool empty = v.empty();                  // size == 0
v[i];                                    // i-th element (NO bounds check) — fastest
v.at(i);                                 // i-th element WITH bounds check (throws if out of range)
v.front();                               // first element
v.back();                                // last element
int* p = v.data();                       // raw pointer to underlying array

// ---------- modification ----------
v.push_back(x);                          // add x at end (amortized O(1))
v.pop_back();                            // remove last element
v.insert(v.begin() + pos, x);            // insert x at index pos (O(n))
v.insert(v.begin() + pos, {1,2,3});      // insert multiple values
v.erase(v.begin() + pos);                // erase element at index pos (O(n))
v.erase(v.begin() + lo, v.begin() + hi); // erase range [lo, hi)
v.clear();                               // remove all elements (size becomes 0)
v.resize(n);                             // make size n (add zeros or truncate)
v.resize(n, val);                        // make size n, new elements = val
v.assign(10, 5);                         // replace contents: 10 elements all = 5
v.swap(v2);                              // swap contents with another vector (O(1))

// ---------- capacity ----------
v.capacity();                            // allocated space (>= size)
v.reserve(100);                          // pre-allocate space for 100 elements (avoid reallocations)
v.shrink_to_fit();                       // capacity = size (free unused memory)

// ---------- 2D vector (matrix / grid) ----------
vvi grid(n, vi(m));                      // n rows, m columns, all 0
vvi grid2(n, vi(m, -1));                 // all -1
grid[i][j];                              // access cell (i, j)

// ---------- common algorithms on vectors (need #include <algorithm>) ----------
sort(v.begin(), v.end());                         // ascending sort
sort(v.begin(), v.end(), greater<int>());         // descending sort
sort(v.begin(), v.end(), [](int a, int b){ return a > b; }); // custom desc

reverse(v.begin(), v.end());                      // reverse order

int* it = min_element(v.begin(), v.end());        // iterator to min
int* it2 = max_element(v.begin(), v.end());       // iterator to max
int mn = *min_element(v.begin(), v.end());        // min value
int mx = *max_element(v.begin(), v.end());        // max value

int sum = accumulate(v.begin(), v.end(), 0);      // sum (use 0LL for ll to avoid overflow)
int cnt = count(v.begin(), v.end(), x);           // count occurrences of x

auto it3 = find(v.begin(), v.end(), x);           // iterator to first x, or end() if not found
bool present = (find(v.begin(), v.end(), x) != v.end());

// binary search (vector MUST be sorted first)
bool found = binary_search(v.begin(), v.end(), x);           // true if x exists
auto lb = lower_bound(v.begin(), v.end(), x);                // first element >= x
auto ub = upper_bound(v.begin(), v.end(), x);                // first element > x
int idx_lb = lb - v.begin();                                 // index of lower_bound

// remove duplicates (MUST be sorted first) — returns new logical end
v.erase(unique(v.begin(), v.end()), v.end());

// ---------- example usage ----------
void demo_vector(){
    vi v = {4, 1, 3, 2, 2};
    sort(v.begin(), v.end());                 // {1,2,2,3,4}
    v.erase(unique(v.begin(), v.end()), v.end());// {1,2,3,4}
    v.push_back(5);                           // {1,2,3,4,5}
    cout << v[2] << "\n";                     // 3
    cout << *lower_bound(v.begin(), v.end(), 3) << "\n"; // 3
    cout << accumulate(v.begin(), v.end(), 0) << "\n";     // 15
}
