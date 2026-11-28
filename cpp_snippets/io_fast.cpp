// ============================================================================
// FAST INPUT / OUTPUT — copy the parts you need into your contest file
// ============================================================================

// Call ONCE at the very start of main():
//   ios::sync_with_stdio(false);
//   cin.tie(nullptr);
// (macro FAST_IO() does both — see template.cpp)

// ---------- read a single int fast ----------
inline int readInt(){
    int x = 0; char c = cin.get();
    while(c < '0' || c > '9') c = cin.get();
    while(c >= '0' && c <= '9'){ x = x*10 + (c - '0'); c = cin.get(); }
    return x;
}

// ---------- read a line as string ----------
inline string readLine(){
    string s;
    getline(cin, s);
    return s;
}

// ---------- fast output: build in string, print once ----------
// Useful when printing many lines (avoids cout flush overhead)
string out;
void printInt(int x){
    if(x == 0){ out.push_back('0'); out.push_back('\n'); return; }
    if(x < 0){ out.push_back('-'); x = -x; }
    char buf[12]; int n = 0;
    while(x){ buf[n++] = char('0' + x%10); x /= 10; }
    while(n) out.push_back(buf[--n]);
    out.push_back('\n');
}
void flushOut(){ cout << out; }

// ---------- reading all ints from stdin into a vector ----------
vi readAllInts(){
    vi v; int x;
    while(cin >> x) v.push_back(x);
    return v;
}

// Usage example:
//   FAST_IO();
//   int n = readInt();
//   vi a(n);
//   for(int& x : a) cin >> x;
//   ... solve ...
//   flushOut();
