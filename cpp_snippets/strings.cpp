#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// ============================================================================
// STRING — copy-paste ready. Header: #include <string> (in bits/stdc++.h)
// ============================================================================

// ---------- creation ----------
void str_create(){
    string s;                                // empty
    string s2 = "hello";                     // from literal
    string s3(5, 'a');                       // "aaaaa"
    string s4(s2);                           // copy
    string s5 = s2.substr(1, 3);             // "ell"
    cout << s3 << " " << s5 << "\n";
}

// ---------- size / access ----------
void str_access(){
    string s = "hello";
    int n = (int)s.size();
    char c = s[0];                           // no bounds check
    char c2 = s.at(0);                       // bounds check
    char first = s.front(), last = s.back();
    cout << n << " " << c << " " << first << last << "\n";
}

// ---------- modification ----------
void str_modify(){
    string s = "abc";
    s.push_back('x'); s.pop_back();          // append/remove last char
    s += "world"; s.append(3, '!');          // append
    s.insert(3, "XY");                       // insert at index pos
    s.erase(0, 1);                           // erase len chars from pos
    s.clear();                               // empty
}

// ---------- search ----------
void str_search(){
    string s = "codequest 4.0";
    size_t pos = s.find("quest");            // npos if not found
    bool found = (s.find("sub") != string::npos);
    size_t fpos = s.find_first_of("aeiou");  // first vowel index
    cout << pos << " " << found << " " << fpos << "\n";
}

// ---------- substring / compare / convert ----------
void str_sub_convert(){
    string s = "codequest";
    string sub = s.substr(0, 4);             // "code"
    string sub2 = s.substr(4);               // "quest"
    bool eq = (s == string("codequest"));
    int x = stoi("42");                      // string -> int
    ll xl = stoll("42");                     // string -> long long
    double d = stod("3.14");                 // string -> double
    string s2 = to_string(42);               // int -> string
    cout << sub << " " << sub2 << " " << eq << " " << x << " " << s2 << "\n";
}

// ---------- trim & split helpers ----------
string trim(const string& s){
    size_t a = s.find_first_not_of(" \t\r\n");
    size_t b = s.find_last_not_of(" \t\r\n");
    if(a == string::npos) return "";
    return s.substr(a, b - a + 1);
}
vector<string> split(const string& s, char delim){
    vector<string> tokens;
    stringstream ss(s);
    string item;
    while(getline(ss, item, delim)) tokens.push_back(item);
    return tokens;
}

// ============================================================================

void solve(){
    str_create(); str_access(); str_modify(); str_search(); str_sub_convert();

    string s = "codequest 4.0";
    cout << s.size() << "\n";
    cout << s.find("quest") << "\n";
    string t = s.substr(0, 8);
    reverse(t.begin(), t.end());
    cout << t << "\n";
    cout << to_string(42) << "\n";
    int x = stoi("42");

    cout << trim("  hi  ") << "\n";
    auto toks = split("a,b,c", ',');
    for(auto& t : toks) cout << t << "|";
    cout << "\n";
}

int main(){
    ios::sync_with_stdio(false); cin.tie(nullptr);
    solve();
    return 0;
}
