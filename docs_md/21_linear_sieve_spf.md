# 21. Linear Sieve + Smallest Prime Factor (SPF)

Fast primality test + O(log n) factorization for many queries. Essential for 1400–2000 number theory problems where you factorize many numbers up to a bound.

## When to use

- You need to factorize many numbers ≤ N (e.g. N = 10^6 or 2×10^5).
- You need the smallest prime factor of every number up to N.
- Trial division (O(√n) per number) is too slow for many queries.

## Linear sieve (O(N)) — produces primes[] + spf[]

```cpp
const int MAXN = 200005;
int spf[MAXN];                 // smallest prime factor of each number
vector<int> primes;

void linearSieve(int n){
    for(int i = 2; i <= n; i++){
        if(spf[i] == 0){       // i is prime
            spf[i] = i;
            primes.push_back(i);
        }
        for(int p : primes){
            if(p > spf[i] || (ll)i * p > n) break;
            spf[i * p] = p;    // i * p's smallest prime factor is p
        }
    }
}
// Call linearSieve(MAXN - 1) once at start of main()
```

## Fast factorization using SPF — O(log n) per number

```cpp
// Returns vector of {prime, exponent}
vector<pair<int,int>> factorizeFast(int x){
    vector<pair<int,int>> factors;
    while(x > 1){
        int p = spf[x], cnt = 0;
        while(x % p == 0){ x /= p; cnt++; }
        factors.push_back({p, cnt});
    }
    return factors;
}

// Example: factorize(72) -> {2,3}, {3,2}  (72 = 2^3 * 3^2)
```

## Primality test using SPF

```cpp
bool isPrimeSPF(int x){
    if(x < 2) return false;
    return spf[x] == x;   // prime iff its smallest prime factor is itself
}
```

## Number of divisors from factorization

```cpp
// If x = p1^e1 * p2^e2 * ... then number of divisors = (e1+1)*(e2+1)*...
ll countDivisors(int x){
    ll ans = 1;
    for(auto [p, e] : factorizeFast(x)) ans *= (e + 1);
    return ans;
}
```

## Pitfalls

- `spf[i] == 0` check identifies primes; composites get `spf` set during the sieve.
- The inner loop breaks when `p > spf[i]` — this is what makes it linear (each composite marked once by its SPF).
- For numbers > MAXN, use trial division or Miller-Rabin instead.

---
