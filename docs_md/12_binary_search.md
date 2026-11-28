# 12. Binary Search (on value + on answer)

## 12.1 Binary search on value (sorted array)

```cpp
bool found = binary_search(v.begin(), v.end(), x);
auto lb = lower_bound(v.begin(), v.end(), x);   // first >= x
auto ub = upper_bound(v.begin(), v.end(), x);   // first > x
int idx = (int)(lb - v.begin());
```

## 12.2 Binary search on answer (monotonic predicate)

Template: find min/max X such that `check(X)` is true, where check is monotonic.

```cpp
// Find minimum X such that check(X) == true
// check must be: false, false, ..., false, true, true, ..., true
ll lo = 0, hi = 1e18, ans = -1;
while(lo <= hi){
    ll mid = lo + (hi - lo) / 2;
    if(check(mid)){
        ans = mid;
        hi = mid - 1;     // try smaller
    } else {
        lo = mid + 1;     // need larger
    }
}
// ans = minimum X (or -1 if none)
```

### Variant: find maximum X such that check(X) == true

```cpp
ll lo = 0, hi = 1e18, ans = -1;
while(lo <= hi){
    ll mid = lo + (hi - lo) / 2;
    if(check(mid)){
        ans = mid;
        lo = mid + 1;     // try larger
    } else {
        hi = mid - 1;
    }
}
```

## 12.3 Custom binary search on integers (when range is known)

```cpp
// first index i in [0, n) such that ok(i) is true; ok is monotonic
int firstTrue(int n, function<bool(int)> ok){
    int lo = 0, hi = n;   // answer in [0, n]
    while(lo < hi){
        int mid = lo + (hi - lo) / 2;
        if(ok(mid)) hi = mid;
        else lo = mid + 1;
    }
    return lo;   // == n if none
}
```

## 12.4 Example: aggressive cows (classic binary search on answer)

```cpp
// stalls[] sorted; place k cows, maximize minimum distance
bool canPlace(ll d, const vi& stalls, int k){
    int cnt = 1, last = stalls[0];
    for(int i = 1; i < (int)stalls.size(); i++)
        if(stalls[i] - last >= d){ cnt++; last = stalls[i]; }
    return cnt >= k;
}

void solve(){
    int n, k; cin >> n >> k;
    vi stalls(n);
    for(int& x : stalls) cin >> x;
    sort(stalls.begin(), stalls.end());
    ll lo = 0, hi = stalls.back() - stalls.front(), ans = 0;
    while(lo <= hi){
        ll mid = lo + (hi - lo) / 2;
        if(canPlace(mid, stalls, k)){ ans = mid; lo = mid + 1; }
        else hi = mid - 1;
    }
    cout << ans << '\n';
}
```

---
