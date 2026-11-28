// ============================================================================
// MATH / NUMBER-THEORY UTILITIES — copy-paste ready
// Includes: pgcd (gcd), ppcm (lcm), modular arithmetic, primes, power, factorial
// ============================================================================

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// ---------------- PGCD / GCD (greatest common divisor) ----------------
// Euclid's algorithm. pgcd(0, b) = b.
int pgcd(int a, int b){
    while(b){ int t = a % b; a = b; b = t; }
    return a;
}
ll pgcd_ll(ll a, ll b){
    while(b){ ll t = a % b; a = b; b = t; }
    return a;
}

// ---------------- PPCM / LCM ----------------
// lcm(a,b) = a / gcd(a,b) * b  (divide first to avoid overflow)
int ppcm(int a, int b){ return a / pgcd(a, b) * b; }
ll ppcm_ll(ll a, ll b){ return a / pgcd_ll(a, b) * b; }

// ---------------- extended Euclid: ax + by = gcd(a,b) ----------------
// returns gcd, sets x, y
ll extGcd(ll a, ll b, ll &x, ll &y){
    if(b == 0){ x = 1; y = 0; return a; }
    ll x1, y1;
    ll g = extGcd(b, a % b, x1, y1);
    x = y1;
    y = x1 - (a / b) * y1;
    return g;
}

// modular inverse of a mod m (m must be prime, or gcd(a,m)=1)
// returns a^{-1} mod m
ll modInv(ll a, ll m){
    ll x, y;
    extGcd(a % m, m, x, y);
    return (x % m + m) % m;
}

// ---------------- fast modular exponentiation: a^b % m ----------------
ll modPow(ll a, ll b, ll m){
    ll r = 1 % m; a %= m; if(a < 0) a += m;
    while(b > 0){
        if(b & 1) r = (r * a) % m;
        a = (a * a) % m;
        b >>= 1;
    }
    return r;
}

// nCr % MOD using Fermat (MOD prime), precompute fact & invfact up to N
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

// ---------------- primality test (deterministic Miller-Rabin for 64-bit) ----------------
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
        bool composite = true;
        for(int r = 1; r < s; r++){
            x = (x * x) % n;
            if(x == n - 1){ composite = false; break; }
        }
        if(composite) return false;
    }
    return true;
}

// ---------------- sieve of Eratosthenes: primes up to N ----------------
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

// prime factorization of n (trial division using precomputed primes)
// returns vector of {prime, exponent}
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

// ---------------- Euler totient phi(n) ----------------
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

// ============================================================================

void solve(){
    // demo
    cout << "pgcd(48,18) = " << pgcd(48, 18) << "\n";       // 6
    cout << "ppcm(48,18) = " << ppcm(48, 18) << "\n";       // 144
    cout << "modPow(2,10,1000) = " << modPow(2, 10, 1000) << "\n"; // 24
    cout << "isPrime(97) = " << isPrime(97) << "\n";        // 1
}

int main(){
    ios::sync_with_stdio(false); cin.tie(nullptr);
    sieve(100000);
    precomputeFactorials();
    int t = 1; cin >> t;
    while(t--) solve();
    return 0;
}
