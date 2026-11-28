# C++ pour la Programmation Competitive — Fonctions & Utilitaires
## CodeQuest 4.0 (INSAT) — Document de reference pour concours

Ce document regroupe TOUTES les fonctions C++ utiles en competitive programming :
basiques, avancees, essentielles, et utilitaires "qui facilitent la vie" (pgcd, etc.).
Chaque bloc est copie-colle directement dans ton fichier de concours.

---

## 1. Boilerplate de concours (template a copier-coller)

```cpp
#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using vi = vector<int>;
using vll = vector<long long>;
using pii = pair<int,int>;

#define FAST_IO() do { ios::sync_with_stdio(false); cin.tie(nullptr); } while(0)

const int INF = 1e9 + 7;
const ll INFLL = 1e18 + 7;
const int MOD = 1e9 + 7;

void solve(){
    // ta solution ici
}

int main(){
    FAST_IO();
    int t = 1;
    // cin >> t;  // decommenter si plusieurs tests
    while(t--) solve();
    return 0;
}
```

`FAST_IO()` desactive la synchronisation C/C++ et le lien cin-cout : indispensable
quand tu lis/ecris beaucoup de donnees (sinon TLE).

---

## 2. Entrees / Sorties rapides

| Utilisation | Code |
|-------------|------|
| Desactiver sync | `ios::sync_with_stdio(false);` |
| Delier cin/cout | `cin.tie(nullptr);` |
| Lire un entier | `cin >> x;` |
| Lire une ligne | `getline(cin, s);` |
| Lire jusqu'a EOF | `while(cin >> x) v.push_back(x);` |
| Ecrire rapidement | `cout << x << '\n';` (eviter `endl` qui flush) |

**Astuce :** n'utilise JAMAIS `endl` dans une boucle serree, prefere `'\n'`.

---

## 3. Mathematiques & Arithmetique (essentiel + "qui facilite la vie")

### 3.1 PGCD (GCD) — l'utilitaire indispensable
```cpp
// PGCD par Euclide. pgcd(0, b) = b.
int pgcd(int a, int b){
    while(b){ int t = a % b; a = b; b = t; }
    return a;
}
ll pgcd_ll(ll a, ll b){
    while(b){ ll t = a % b; a = b; b = t; }
    return a;
}
```
Usage : `pgcd(48, 18)` -> `6`.

### 3.2 PPCM (LCM)
```cpp
// a / gcd(a,b) * b  (on divise D'ABORD pour eviter le depot)
int ppcm(int a, int b){ return a / pgcd(a, b) * b; }
ll ppcm_ll(ll a, ll b){ return a / pgcd_ll(a, b) * b; }
```
Usage : `ppcm(48, 18)` -> `144`.

### 3.3 Euclide etendu (ax + by = pgcd(a,b))
```cpp
// retourne pgcd, remplit x et y
ll extGcd(ll a, ll b, ll &x, ll &y){
    if(b == 0){ x = 1; y = 0; return a; }
    ll x1, y1;
    ll g = extGcd(b, a % b, x1, y1);
    x = y1;
    y = x1 - (a / b) * y1;
    return g;
}
```

### 3.4 Inverse modular (a^{-1} mod m, m premier)
```cpp
ll modInv(ll a, ll m){
    ll x, y;
    extGcd(a % m, m, x, y);
    return (x % m + m) % m;
}
```

### 3.5 Puissance rapide modulaire (a^b % m)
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
```
Usage : `modPow(2, 10, 1000)` -> `24`.

### 3.6 nCr % MOD (MOD premier, factorials precalcules)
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
```
Appeler `precomputeFactorials()` une fois au depart.

### 3.7 Test de primalite (Miller-Rabin deterministe 64-bit)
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

### 3.8 Tamis d'Eratosthene (premier jusqu'a N)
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
```

### 3.9 Factorisation en facteurs premiers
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

### 3.10 Indicatrice d'Euler phi(n)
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

---

## 4. Algorithmes de base (trier, chercher, compter)

Toutes require `#include <algorithm>` (deja dans `bits/stdc++.h`). Le tableau doit etre **trie** pour la recherche binaire.

| Fonction | Role | Complexite |
|----------|------|------------|
| `sort(v.begin(), v.end())` | Tri croissant | O(n log n) |
| `sort(..., greater<int>())` | Tri decroissant | O(n log n) |
| `stable_sort(...)` | Tri stable (garde l'ordre des egaux) | O(n log n) |
| `reverse(...)` | Inverse l'ordre | O(n) |
| `min(a,b)` / `max(a,b)` | Min / max de deux | O(1) |
| `min({a,b,c})` | Min de plusieurs | O(n) |
| `clamp(val, lo, hi)` | Borne val dans [lo,hi] | O(1) |
| `lower_bound(..., x)` | Premier element >= x | O(log n) |
| `upper_bound(..., x)` | Premier element > x | O(log n) |
| `binary_search(..., x)` | x present ? | O(log n) |
| `min_element / max_element` | Iterateur min / max | O(n) |
| `accumulate(..., 0LL)` | Somme (TOUJOURS `0LL`!) | O(n) |
| `count(..., x)` | Nombre d'occurrences de x | O(n) |
| `find(..., x)` | Premier x ou `end()` | O(n) |
| `unique(...)` + `erase` | Supprime doublons (apres tri) | O(n) |
| `next_permutation(...)` | Permutation suivante | O(n) |

**PIEGE CLASSIQUE :** `accumulate(v.begin(), v.end(), 0)` avec `0` (int) provoque un depot
si la somme depasse 2^31. Utilise TOUJOURS `0LL`.

---

## 5. Conversion nombre <-> chaine

| Conversion | Code |
|------------|------|
| string -> int | `int x = stoi(s);` |
| string -> long long | `ll x = stoll(s);` |
| string -> double | `double d = stod(s);` |
| int -> string | `string s = to_string(x);` |
| char -> int | `int x = c - '0';` |
| int -> char | `char c = '0' + x;` |

---

## 6. Fonctions utilitaires "gain de temps" (copie-colle)

```cpp
// Trim espaces d'une chaine
string trim(const string& s){
    size_t a = s.find_first_not_of(" \t\r\n");
    size_t b = s.find_last_not_of(" \t\r\n");
    if(a == string::npos) return "";
    return s.substr(a, b - a + 1);
}

// Split une chaine par un separateur
vector<string> split(const string& s, char delim){
    vector<string> tokens;
    stringstream ss(s);
    string item;
    while(getline(ss, item, delim)) tokens.push_back(item);
    return tokens;
}

// Compression de coordonnees (map valeur -> rang 0-indexe)
map<int,int> compress(const vi& a){
    vi b = a;
    sort(b.begin(), b.end());
    b.erase(unique(b.begin(), b.end()), b.end());
    map<int,int> comp;
    for(int i = 0; i < (int)b.size(); i++) comp[b[i]] = i;
    return comp;
}
```

---

## 7. Mémo / checklist avant de rendre

- [ ] `FAST_IO()` appele au debut de `main()`
- [ ] `accumulate` utilise `0LL` (pas `0`)
- [ ] `lower_bound`/`upper_bound`/`binary_search` sur un tableau TRIE
- [ ] Pas d'`endl` dans une boucle serree (utiliser `'\n'`)
- [ ] `pgcd`/`ppcm` diviser avant multiplier pour eviter le depot
- [ ] Indices 0-based ou 1-based coherents partout

---

Fichiers associes (dossier `cpp_snippets/`) : `math_utils.cpp`, `algorithms.cpp`,
`template.cpp`, `io_fast.cpp` — copies prêtes à coller.
