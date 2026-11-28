# 27. Ternary Search — Unimodal Function Optimization

Finds the minimum or maximum of a unimodal function (increases then decreases, or vice versa) in O(log(range/eps)).

## When to use

- Function f(x) is unimodal on [l, r] (single peak/valley).
- You can't solve analytically; binary search on derivative doesn't apply directly.
- Common: minimize max of two monotone functions, convex cost functions.

## Ternary search (continuous, O(log((r-l)/eps)))

```cpp
double f(double x);   // your unimodal function

double ternarySearch(double l, double r, double eps = 1e-9, bool wantMax = true){
    while(r - l > eps){
        double m1 = l + (r - l) / 3;
        double m2 = r - (r - l) / 3;
        double f1 = f(m1), f2 = f(m2);
        if(wantMax){
            if(f1 < f2) l = m1;   // max is to the right
            else        r = m2;   // max is to the left
        } else {
            if(f1 < f2) r = m2;   // min is to the left
            else        l = m1;   // min is to the right
        }
    }
    return f((l + r) / 2);
}
```

## Ternary search (integer domain)

```cpp
// f defined on integers, unimodal, find x maximizing f(x) in [l, r]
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
        if(wantMax ? v > bestVal : v < bestVal){
            best = x; bestVal = v;
        }
    }
    return best;
}
```

## Pitfalls

- **Only works on unimodal functions.** If f has multiple local optima, ternary search gives wrong answer.
- Integer version: the final linear scan over the small remaining range (≤3 points) is essential.
- Use enough iterations / small eps; 200–300 iterations is typical for 1e-6 precision.
- If f is actually monotone, binary search is simpler and correct.

---
