// ============================================================================
// CHINESE REMAINDER THEOREM (CRT) — copy-paste ready
// Solves x ≡ aᵢ (mod mᵢ); handles coprime and non-coprime moduli
// ============================================================================

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

ll extGcd(ll a, ll b, ll &x, ll &y){
    if(b == 0){ x = 1; y = 0; return a; }
    ll x1, y1;
    ll g = extGcd(b, a % b, x1, y1);
    x = y1;
    y = x1 - (a / b) * y1;
    return g;
}

// Merge x ≡ a1 (mod m1) and x ≡ a2 (mod m2)
// Returns {x, lcm(m1,m2)} or {-1,-1} if incompatible
pair<ll,ll> crtPair(ll a1, ll m1, ll a2, ll m2){
    ll x, y;
    ll g = extGcd(m1, m2, x, y);
    if((a2 - a1) % g != 0) return {-1, -1};
    ll lcm = m1 / g * m2;
    ll p = ((a2 - a1) / g) % (m2 / g);
    if(p < 0) p += m2 / g;
    ll res = (a1 + (m1 % lcm) * ((p * x) % (m2 / g)) % lcm) % lcm;
    if(res < 0) res += lcm;
    return {res, lcm};
}

// Fold many congruences
pair<ll,ll> crt(vector<ll>& a, vector<ll>& m){
    ll r = a[0], M = m[0];
    for(size_t i = 1; i < a.size(); i++){
        auto [nr, nM] = crtPair(r, M, a[i], m[i]);
        if(nr == -1) return {-1, -1};
        r = nr; M = nM;
    }
    return {r, M};
}

// ============================================================================

void solve(){
    // x ≡ 2 (mod 3), x ≡ 3 (mod 5), x ≡ 2 (mod 7) -> x = 23
    vector<ll> a = {2, 3, 2};
    vector<ll> m = {3, 5, 7};
    auto [r, M] = crt(a, m);
    cout << "x = " << r << " (mod " << M << ")\n";   // x = 23 (mod 105)

    // Incompatible: x ≡ 1 (mod 4), x ≡ 3 (mod 6) -> gcd=2, 3-1=2 not div by 2? actually 2%2=0 so compatible; try x≡1(mod4), x≡2(mod6): diff=1, gcd=2, 1%2!=0 -> no solution
    vector<ll> a2 = {1, 2};
    vector<ll> m2 = {4, 6};
    auto [r2, M2] = crt(a2, m2);
    cout << "incompatible test: x = " << r2 << '\n';   // -1
}

int main(){
    ios::sync_with_stdio(false); cin.tie(nullptr);
    solve();
    return 0;
}
