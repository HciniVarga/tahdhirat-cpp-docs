# 15. Advanced String Algorithms: KMP, Z, Hashing

## 15.1 KMP — prefix function (pattern matching O(n+m))

```cpp
vector<int> prefixFunction(const string& s){
    int n = (int)s.size();
    vector<int> pi(n, 0);
    for(int i = 1; i < n; i++){
        int j = pi[i - 1];
        while(j > 0 && s[i] != s[j]) j = pi[j - 1];
        if(s[i] == s[j]) j++;
        pi[i] = j;
    }
    return pi;
}

// KMP search: find all occurrences of pattern in text
vector<int> kmpSearch(const string& text, const string& pattern){
    string s = pattern + "#" + text;
    vector<int> pi = prefixFunction(s);
    int m = (int)pattern.size();
    vector<int> occ;
    for(int i = m + 1; i < (int)s.size(); i++)
        if(pi[i] == m) occ.push_back(i - 2 * m);
    return occ;
}
```

## 15.2 Z-function (O(n))

```cpp
vector<int> zFunction(const string& s){
    int n = (int)s.size();
    vector<int> z(n, 0);
    int l = 0, r = 0;
    for(int i = 1; i < n; i++){
        if(i < r) z[i] = min(r - i, z[i - l]);
        while(i + z[i] < n && s[z[i]] == s[i + z[i]]) z[i]++;
        if(i + z[i] > r){ l = i; r = i + z[i]; }
    }
    return z;
}
// z[i] = longest common prefix of s and s[i..]
```

## 15.3 Rolling hash (Rabin-Karp)

```cpp
const ll MOD = 1e9 + 7;
const ll BASE = 131;

vector<ll> powB;
void initPow(int n){
    powB.assign(n + 1, 1);
    for(int i = 1; i <= n; i++) powB[i] = powB[i-1] * BASE % MOD;
}

vector<ll> buildHash(const string& s){
    int n = (int)s.size();
    vector<ll> h(n + 1, 0);
    for(int i = 0; i < n; i++)
        h[i + 1] = (h[i] * BASE + s[i]) % MOD;
    return h;
}

ll getHash(const vector<ll>& h, int l, int r){  // [l, r) 0-indexed
    return (h[r] - h[l] * powB[r - l] % MOD + MOD) % MOD;
}
```

## 15.4 Example: count pattern occurrences with KMP

```cpp
void solve(){
    string text, pattern;
    cin >> text >> pattern;
    auto occ = kmpSearch(text, pattern);
    cout << occ.size() << '\n';
    for(int pos : occ) cout << pos << ' ';
    cout << '\n';
}
```

---
