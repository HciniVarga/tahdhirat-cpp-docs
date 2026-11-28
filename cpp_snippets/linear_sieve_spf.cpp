// ============================================================================
// LINEAR SIEVE + SMALLEST PRIME FACTOR (SPF) — copy-paste ready
// O(N) sieve, O(log n) factorization per number using SPF
// ============================================================================

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

const int MAXN = 200005;
int spf[MAXN];                   // smallest prime factor of each number
vector<int> primes;

void linearSieve(int n){
    for(int i = 2; i <= n; i++){
        if(spf[i] == 0){         // i is prime
            spf[i] = i;
            primes.push_back(i);
        }
        for(int p : primes){
            if(p > spf[i] || (ll)i * p > n) break;
            spf[i * p] = p;      // smallest prime factor of i*p is p
        }
    }
}

// Fast factorization using SPF — O(log x) per number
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

bool isPrimeSPF(int x){
    if(x < 2) return false;
    return spf[x] == x;
}

// Number of divisors from factorization
ll countDivisors(int x){
    ll ans = 1;
    for(auto [p, e] : factorizeFast(x)) ans *= (e + 1);
    return ans;
}

// ============================================================================

void solve(){
    linearSieve(MAXN - 1);
    cout << "primes up to 30: ";
    for(int p : primes) if(p <= 30) cout << p << ' ';
    cout << '\n';

    auto f = factorizeFast(72);           // 72 = 2^3 * 3^2
    cout << "72 = ";
    for(auto [p, e] : f) cout << p << "^" << e << " ";
    cout << '\n';

    cout << "isPrimeSPF(97) = " << isPrimeSPF(97) << '\n';  // 1
    cout << "countDivisors(72) = " << countDivisors(72) << '\n';  // 12
}

int main(){
    ios::sync_with_stdio(false); cin.tie(nullptr);
    solve();
    return 0;
}
