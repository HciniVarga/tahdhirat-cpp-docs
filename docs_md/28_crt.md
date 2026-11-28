# 28. Chinese Remainder Theorem (CRT)

Solves systems of congruences x ≡ aᵢ (mod mᵢ). Handles both coprime and non-coprime moduli. Useful for number theory problems with modular constraints.

## When to use

- Find x satisfying multiple remainder conditions.
- Combine results from mod-prime computations.
- "Smallest x such that x % mᵢ = aᵢ for all i".

## Extended Euclid recap

```cpp
ll extGcd(ll a, ll b, ll &x, ll &y){
    if(b == 0){ x = 1; y = 0; return a; }
    ll x1, y1;
    ll g = extGcd(b, a % b, x1, y1);
    x = y1;
    y = x1 - (a / b) * y1;
    return g;
}
```

## CRT for two congruences (general, handles non-coprime)

```cpp
// Solve x ≡ a1 (mod m1), x ≡ a2 (mod m2)
// Returns {x, lcm(m1,m2)} or {-1, -1} if no solution
pair<ll,ll> crtPair(ll a1, ll m1, ll a2, ll m2){
    ll x, y;
    ll g = extGcd(m1, m2, x, y);
    if((a2 - a1) % g != 0) return {-1, -1};   // incompatible
    ll lcm = m1 / g * m2;
    ll diff = (a2 - a1) % g;                   // should be 0 here
    // x = a1 + m1 * ((a2 - a1)/g * x mod (m2/g))
    ll p = (a2 - a1) / g % (m2 / g);
    if(p < 0) p += m2 / g;
    ll res = (a1 + m1 % lcm * (p * x % (m2 / g)) % lcm) % lcm;
    if(res < 0) res += lcm;
    return {res, lcm};
}
```

## CRT for many congruences

```cpp
// Fold pairs: start with x ≡ a[0] (mod m[0]), merge with each next
pair<ll,ll> crt(vector<ll>& a, vector<ll>& m){
    ll r = a[0], M = m[0];
    for(size_t i = 1; i < a.size(); i++){
        auto [nr, nM] = crtPair(r, M, a[i], m[i]);
        if(nr == -1) return {-1, -1};   // no solution
        r = nr; M = nM;
    }
    return {r, M};
}
```

## Pitfalls

- Intermediate products can overflow `ll`; use `__int128` or `long double` for multiplication when moduli are large (~10^9+).
- Non-coprime moduli: solution exists iff aᵢ ≡ aⱼ (mod gcd(mᵢ, mⱼ)) for all pairs.
- Result is unique modulo lcm of all moduli; the smallest non-negative solution is `r % M`.

---
