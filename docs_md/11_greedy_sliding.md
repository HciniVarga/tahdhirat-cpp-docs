# 11. Greedy, Two Pointers, Sliding Window, Prefix/Suffix Sums

## 11.1 Prefix sums (range sum queries O(1))

```cpp
// 1D
vector<ll> pref(n + 1, 0);
for(int i = 0; i < n; i++) pref[i + 1] = pref[i] + a[i];
// sum [l, r] inclusive = pref[r + 1] - pref[l]

// 2D (grid)
vector<vector<ll>> pref(n + 1, vector<ll>(m + 1, 0));
for(int i = 0; i < n; i++)
    for(int j = 0; j < m; j++)
        pref[i+1][j+1] = pref[i][j+1] + pref[i+1][j] - pref[i][j] + grid[i][j];
// sum of subgrid (r1,c1)..(r2,c2) inclusive:
// pref[r2+1][c2+1] - pref[r1][c2+1] - pref[r2+1][c1] + pref[r1][c1]
```

## 11.2 Suffix sums

```cpp
vector<ll> suff(n + 1, 0);
for(int i = n - 1; i >= 0; i--) suff[i] = suff[i + 1] + a[i];
```

## 11.3 Two pointers (sorted array)

```cpp
// find pair with sum = target
int l = 0, r = n - 1;
while(l < r){
    int s = a[l] + a[r];
    if(s == target) { /* found */ break; }
    if(s < target) l++; else r--;
}

// count pairs satisfying condition
ll count = 0;
for(int l = 0, r = n - 1; l < r; ){
    if(condition(a[l], a[r])){ count += r - l; l++; }
    else r--;
}
```

## 11.4 Sliding window (fixed size k)

```cpp
ll sum = 0;
for(int i = 0; i < k; i++) sum += a[i];
ll best = sum;
for(int i = k; i < n; i++){
    sum += a[i] - a[i - k];
    best = max(best, sum);
}
```

## 11.5 Sliding window (variable size — two pointers)

```cpp
// longest subarray with sum <= limit
int l = 0;
ll sum = 0;
int best = 0;
for(int r = 0; r < n; r++){
    sum += a[r];
    while(sum > limit && l <= r){ sum -= a[l]; l++; }
    best = max(best, r - l + 1);
}
```

## 11.6 Greedy patterns

```cpp
// Activity selection: sort by end time, pick earliest finishing
sort(intervals.begin(), intervals.end(), [](auto& a, auto& b){
    return a.second < b.second;
});
int lastEnd = -INF, count = 0;
for(auto& [s, e] : intervals){
    if(s >= lastEnd){ count++; lastEnd = e; }
}

// Coin change greedy (only works for canonical coin systems)
sort(coins.begin(), coins.end(), greater<int>());
int count = 0;
for(int c : coins){
    count += amount / c;
    amount %= c;
}
```

## 11.7 Example: max subarray sum (Kadane)

```cpp
ll best = -INFLL, cur = 0;
for(int x : a){
    cur = max<ll>(x, cur + x);
    best = max(best, cur);
}
```

---
