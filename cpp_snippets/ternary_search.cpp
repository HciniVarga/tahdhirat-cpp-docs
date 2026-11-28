// ============================================================================
// TERNARY SEARCH — copy-paste ready
// Unimodal function minimization/maximization
// ============================================================================

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// Continuous ternary search: maximize f on [l, r]
double ternarySearch(double l, double r, function<double(double)> f, bool wantMax = true, double eps = 1e-9){
    while(r - l > eps){
        double m1 = l + (r - l) / 3;
        double m2 = r - (r - l) / 3;
        double f1 = f(m1), f2 = f(m2);
        if(wantMax){
            if(f1 < f2) l = m1; else r = m2;
        } else {
            if(f1 < f2) r = m2; else l = m1;
        }
    }
    return f((l + r) / 2);
}

// Integer ternary search: maximize f on integers [l, r]
ll ternarySearchInt(ll l, ll r, function<ll(ll)> f, bool wantMax = true){
    while(r - l > 2){
        ll m1 = l + (r - l) / 3;
        ll m2 = r - (r - l) / 3;
        ll f1 = f(m1), f2 = f(m2);
        if(wantMax){
            if(f1 < f2) l = m1; else r = m2;
        } else {
            if(f1 < f2) r = m2; else l = m1;
        }
    }
    ll best = l, bestVal = f(l);
    for(ll x = l + 1; x <= r; x++){
        ll v = f(x);
        if(wantMax ? v > bestVal : v < bestVal){ best = x; bestVal = v; }
    }
    return best;
}

// ============================================================================

void solve(){
    // f(x) = -(x-5)^2 + 25  -> unimodal, max at x=5, value 25
    auto f = [](double x){ return -(x - 5) * (x - 5) + 25; };
    cout << "continuous max = " << ternarySearch(0, 10, f, true) << '\n';  // ~25

    // Integer: f(x) = -(x-7)^2 + 49, max at x=7
    auto fi = [](ll x){ return -(x - 7) * (x - 7) + 49; };
    cout << "integer max at x = " << ternarySearchInt(0, 15, fi, true) << '\n';  // 7
}

int main(){
    ios::sync_with_stdio(false); cin.tie(nullptr);
    solve();
    return 0;
}
