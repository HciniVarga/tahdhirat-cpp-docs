# 3. String (complete reference)

## 3.1 Creation

```cpp
string s;                                // empty
string s2 = "hello";                     // literal
string s3(5, 'a');                       // "aaaaa"
string s4(s2);                           // copy
string s5 = s2.substr(1, 3);             // "ell" (pos, len)
string s6 = s2 + " world";               // concat
```

## 3.2 Access & modification

```cpp
int n = (int)s.size();                   // == s.length()
bool empty = s.empty();
char c = s[i];                           // i-th char (no bounds check)
char c2 = s.at(i);                       // bounds check
char first = s.front(), last = s.back();
s.push_back('x');                        // append char
s.pop_back();                            // remove last char
s += "more";                             // append string
s.append(3, '!');                        // append "!!!"
s.insert(pos, "abc");                    // insert at index pos
s.erase(pos, len);                       // erase len chars from pos
s.erase(pos);                            // erase from pos to end
s.clear();                               // empty
s.resize(n);                             // length n
s.resize(n, 'x');                        // new chars = 'x'
s.replace(pos, len, "replacement");      // replace [pos, pos+len)
```

## 3.3 Search

```cpp
size_t pos = s.find("sub");              // index of first "sub", or string::npos
bool found = (s.find("sub") != string::npos);
size_t pos2 = s.find("sub", start);      // search from index start
size_t rpos = s.rfind("sub");            // last occurrence
size_t fpos = s.find_first_of("aeiou");  // first char matching set
size_t lpos = s.find_last_of("aeiou");   // last char matching set
```

## 3.4 Compare

```cpp
bool eq = (s1 == s2);
bool less = (s1 < s2);                   // lexicographic
int cmp = s1.compare(s2);                // <0, ==0, >0
```

## 3.5 Substring

```cpp
string sub = s.substr(pos);              // pos to end
string sub2 = s.substr(pos, len);        // len chars from pos
```

## 3.6 Convert number <-> string

```cpp
int x = stoi("42");                      // string -> int
ll xl = stoll("42");                     // string -> long long
double d = stod("3.14");                 // string -> double
string s2 = to_string(42);               // int -> string
string s3 = to_string(3.14);             // double -> string
int xi = c - '0';                        // char digit -> int
char cc = '0' + xi;                      // int digit -> char
```

## 3.7 Char classification (<cctype>)

```cpp
isdigit(c); isalpha(c); islower(c); isupper(c); isspace(c);
tolower(c); toupper(c);
```

## 3.8 Helpers: trim & split (copy-paste)

```cpp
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
```

## 3.9 Reverse a string

```cpp
string t = s;
reverse(t.begin(), t.end());
```

---
