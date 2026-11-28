#include <bits/stdc++.h>
using namespace std;
using vi = vector<int>;
using ll = long long;

// ============================================================================
// ALGORITHMS — copy-paste ready.
// ============================================================================

void demo_sort(){
    vi v = {3,1,4,1,5};
    sort(v.begin(), v.end());
    sort(v.begin(), v.end(), greater<int>());
    sort(v.begin(), v.end(), [](int a, int b){ return a > b; });
    stable_sort(v.begin(), v.end());
    partial_sort(v.begin(), v.begin()+2, v.end());
}

void demo_minmax(){
    int a = 3, b = 7, c = 5;
    int mn = min(a, b), mx = max(a, b);
    int mn3 = min({a, b, c}), mx3 = max({a, b, c});
    int cl = clamp(12, 0, 10);           // 10
    vi v = {3,1,4};
    auto [mnIt, mxIt] = minmax_element(v.begin(), v.end());
    int mnVal = *min_element(v.begin(), v.end());
    int mxVal = *max_element(v.begin(), v.end());
    (void)mn; (void)mx; (void)mn3; (void)mx3; (void)cl;
    (void)mnIt; (void)mxIt; (void)mnVal; (void)mxVal;
}

void demo_bsearch(){
    vi v = {1,2,2,3,4,5};                // sorted
    bool found = binary_search(v.begin(), v.end(), 2);
    auto lb = lower_bound(v.begin(), v.end(), 2);  // first >= 2
    auto ub = upper_bound(v.begin(), v.end(), 2);  // first > 2
    int idx_lb = (int)(lb - v.begin());
    int count_eq = (int)(ub - lb);       // elements == 2
    (void)found; (void)lb; (void)ub; (void)idx_lb; (void)count_eq;
}

void demo_nthperm(){
    vi v = {3,1,4,1,5};
    int k = 2;
    nth_element(v.begin(), v.begin()+k, v.end());
    sort(v.begin(), v.end());
    do { } while(next_permutation(v.begin(), v.end()));
}

void demo_revrot(){
    vi v = {1,2,3,4,5};
    reverse(v.begin(), v.end());
    rotate(v.begin(), v.begin()+2, v.end());
}

void demo_accum(){
    vi v = {1,2,3,4,5};
    ll sum = accumulate(v.begin(), v.end(), 0LL);   // 0LL to avoid overflow
    int c = count(v.begin(), v.end(), 3);
    int c2 = count_if(v.begin(), v.end(), [](int x){ return x > 0; });
    auto it = find(v.begin(), v.end(), 3);
    (void)sum; (void)c; (void)c2; (void)it;
}

void demo_transform(){
    vi v = {1,2,3};
    transform(v.begin(), v.end(), v.begin(), [](int x){ return x*2; });
    fill(v.begin(), v.end(), 0);
}

void demo_unique(){
    vi v = {1,2,2,3,1};
    sort(v.begin(), v.end());
    v.erase(unique(v.begin(), v.end()), v.end());   // {1,2,3}
}

// ============================================================================

void solve(){
    demo_sort(); demo_minmax(); demo_bsearch(); demo_nthperm(); demo_revrot();
    demo_accum(); demo_transform(); demo_unique();

    vi v = {3,1,4,1,5,9,2,6};
    sort(v.begin(), v.end());
    v.erase(unique(v.begin(), v.end()), v.end());
    cout << "sum = " << accumulate(v.begin(), v.end(), 0LL) << "\n";
    cout << "min = " << *min_element(v.begin(), v.end()) << "\n";
    cout << "has 4 = " << binary_search(v.begin(), v.end(), 4) << "\n";
    cout << "count 1 = " << count(v.begin(), v.end(), 1) << "\n";
}

int main(){
    ios::sync_with_stdio(false); cin.tie(nullptr);
    solve();
    return 0;
}
