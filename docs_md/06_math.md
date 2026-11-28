# 6. Math & Number Theory

The most copy-paste-heavy section. Includes pgcd (gcd), ppcm (lcm), modular arithmetic, primes, combinatorics.

## 6.1 PGCD / GCD (Euclid)

```cpp
// pgcd(48, 18) = 6 ; pgcd(0, b) = b
int pgcd(int a, int b){
    while(b){ int t = a % b; a = b; b = t; }
    return a;
}
ll pgcd_ll(ll a, ll b){
    while(b){ ll t = a % b; a = b; b = t; }
    return a;
}
// C++17 also: std::gcd(a, b) in <numeric>
```

## 6.2 PPCM / LCM (divide first to avoid overflow)

```cpp
int ppcm(int a, int b){ return a / pgcd(a, b) * b; }
ll ppcm_ll(ll a, ll b){ return a / pgcd_ll(a, b) * b; }
// C++17: std::lcm(a, b) in <numeric>
```

## 6.3 Extended Euclid (ax + by = pgcd(a,b))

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

## 6.4 Modular inverse (a^{-1} mod m, gcd(a,m)=1)

```cpp
ll modInv(ll a, ll m){
    ll x, y;
    extGcd(a % m, m, x, y);
    return (x % m + m) % m;
}
// If m is prime: modInv(a, m) = modPow(a, m-2, m)  (Fermat)
```

## 6.5 Fast modular exponentiation (a^b % m)

```cpp
ll modPow(ll a, ll b, ll m){
    ll r = 1 % m; a %= m; if(a < 0) a += m;
    while(b > 0){
        if(b & 1) r = (r * a) % m;
        a = (a * a) % m;
        b >>= 1;
    }
    return r;
}
// modPow(2, 10, 1000) = 24
```

## 6.6 nCr % MOD (MOD prime, precompute factorials)

```cpp
const int MAXN = 200005;
const ll MOD = 1e9 + 7;
ll fact[MAXN], invFact[MAXN];

void precomputeFactorials(){
    fact[0] = 1;
    for(int i = 1; i < MAXN; i++) fact[i] = fact[i-1] * i % MOD;
    invFact[MAXN-1] = modPow(fact[MAXN-1], MOD - 2, MOD);
    for(int i = MAXN-2; i >= 0; i--) invFact[i] = invFact[i+1] * (i+1) % MOD;
}
ll nCr(int n, int r){
    if(r < 0 || r > n) return 0;
    return fact[n] * invFact[r] % MOD * invFact[n-r] % MOD;
}
// Call precomputeFactorials() once at start of main()
```

## 6.7 Primality test (Miller-Rabin, deterministic 64-bit)

```cpp
bool isPrime(ll n){
    if(n < 2) return false;
    for(ll p : {2,3,5,7,11,13,17,19,23,29,31,37})
        if(n % p == 0) return n == p;
    ll d = n - 1; int s = 0;
    while(d % 2 == 0){ d /= 2; s++; }
    for(ll a : {2,3,5,7,11,13,17,19,23,29,31,37}){
        if(a >= n) continue;
        ll x = modPow(a, d, n);
        if(x == 1 || x == n - 1) continue;
        bool comp = true;
        for(int r = 1; r < s; r++){
            x = (x * x) % n;
            if(x == n - 1){ comp = false; break; }
        }
        if(comp) return false;
    }
    return true;
}
```

## 6.8 Sieve of Eratosthenes (primes up to N)

```cpp
vector<int> primes;
bool isComp[MAXN];
void sieve(int n){
    for(int i = 2; i <= n; i++){
        if(!isComp[i]){
            primes.push_back(i);
            for(ll j = 1LL*i*i; j <= n; j += i) isComp[j] = true;
        }
    }
}
// Call sieve(100000) once; then use primes[]
```

## 6.9 Prime factorization

```cpp
vector<pair<int,int>> factorize(int n){
    vector<pair<int,int>> res;
    for(int p : primes){
        if(1LL*p*p > n) break;
        if(n % p == 0){
            int e = 0;
            while(n % p == 0){ n /= p; e++; }
            res.push_back({p, e});
        }
    }
    if(n > 1) res.push_back({n, 1});
    return res;
}
```

## 6.10 Euler totient phi(n)

```cpp
int phi(int n){
    int res = n;
    for(int p : primes){
        if(1LL*p*p > n) break;
        if(n % p == 0){
            while(n % p == 0) n /= p;
            res -= res / p;
        }
    }
    if(n > 1) res -= res / n;
    return res;
}
```

## 6.11 Modular arithmetic helpers

```cpp
ll add(ll a, ll b, ll m){ return (a + b) % m; }
ll sub(ll a, ll b, ll m){ return (a % m - b % m + m) % m; }
ll mul(ll a, ll b, ll m){ return (a % m) * (b % m) % m; }
ll div_mod(ll a, ll b, ll m){ return mul(a, modInv(b, m), m); }  // a / b mod m
```

## 6.12 Example: pgcd + ppcm + modPow demo

```cpp
void solve(){
    cout << pgcd(48, 18) << '\n';       // 6
    cout << ppcm(48, 18) << '\n';       // 144
    cout << modPow(2, 10, 1000) << '\n'; // 24
    cout << isPrime(97) << '\n';         // 1
}
```

---
