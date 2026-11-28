// ============================================================================
// CONTEST MASTER TEMPLATE — CodeQuest 4.0 (INSAT)
// Copy-paste this whole block into your contest .cpp file.
// Everything you need is pre-included. Delete the demo main() when you submit.
// ============================================================================

#include <bits/stdc++.h>
using namespace std;

// ---------------- fast I/O (call once at start of main) ----------------
#define FAST_IO() do { ios::sync_with_stdio(false); cin.tie(nullptr); } while(0)

// ---------------- common type aliases ----------------
using ll  = long long;
using ull = unsigned long long;
using ld  = long double;
using vi  = vector<int>;
using vll = vector<long long>;
using vvi = vector<vector<int>>;
using pii = pair<int,int>;
using pll = pair<ll,ll>;
using vpii = vector<pair<int,int>>;

const int INF   = 1e9 + 7;
const ll  INFLL = 1e18 + 7;
const int MOD   = 1e9 + 7;   // change per problem

// ============================================================================
// PASTE YOUR REUSABLE FUNCTIONS BELOW (from cpp_snippets/)
// ============================================================================

// Example placeholder — replace with real functions:
int pgcd(int a, int b){ while(b){ a%=b; swap(a,b); } return a; }

// ============================================================================

void solve(){
    // your solution here
}

int main(){
    FAST_IO();
    int t = 1;
    // cin >> t;      // uncomment if multiple test cases
    while(t--) solve();
    return 0;
}
