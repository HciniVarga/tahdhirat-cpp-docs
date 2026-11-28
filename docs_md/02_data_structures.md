# Structures de donnees simples — C++ pour la Programmation Competitive
## CodeQuest 4.0 (INSAT) — VECTOR, STRING, MAP (et sets, piles, files)

Ce document explique COMMENT utiliser correctement `vector`, `string`, `map`,
avec TOUTES leurs fonctions, du plus simple au plus complexe, plus les
structures annexes (set, stack, queue, deque, pair, tuple).
Chaque bloc est copie-colle directement dans ton fichier de concours.

---

## 1. VECTOR — tableau dynamique

Header : `#include <vector>` (deja dans `bits/stdc++.h`).

### Creation
```cpp
vi v;                              // vide
vi v2(5);                          // 5 entiers a 0
vi v3(5, 7);                       // 5 entiers tous = 7
vi v4 = {1,2,3,4,5};               // liste d'initialisation
vi v5(v3);                         // copie
```

### Acces (O(1))
```cpp
int n = v.size();                  // nombre d'elements
bool empty = v.empty();            // true si vide
int x = v[i];                      // i-ieme (PAS de controle de borne — rapide)
int x2 = v.at(i);                  // i-ieme AVEC controle (lance si hors limites)
int first = v.front();             // premier
int last  = v.back();              // dernier
int* p = v.data();                 // pointeur brut sur le tableau
```

### Modification
```cpp
v.push_back(x);                    // ajoute x a la fin (amorti O(1))
v.pop_back();                      // retire le dernier
v.insert(v.begin() + pos, x);      // insere x a l'index pos (O(n))
v.erase(v.begin() + pos);          // supprime a l'index pos (O(n))
v.erase(v.begin()+lo, v.begin()+hi);// supprime [lo, hi)
v.clear();                         // vide tout
v.resize(n);                       // taille n (ajoute des 0 ou tronque)
v.resize(n, val);                  // taille n, nouveaux = val
v.assign(10, 5);                   // remplace : 10 elements tous = 5
v.swap(v2);                        // echange avec v2 (O(1))
```

### Capacite
```cpp
v.capacity();                      // espace alloue (>= size)
v.reserve(100);                    // pre-alloue pour 100 elements (evite les reallocations)
v.shrink_to_fit();                 // capacity = size (libere l'inutile)
```

### Vector 2D (matrice / grille)
```cpp
vvi grid(n, vi(m));                // n lignes, m colonnes, tous a 0
vvi grid2(n, vi(m, -1));           // tous a -1
grid[i][j];                        // cellule (i, j)
```

### Algorithmes sur vector (need <algorithm>)
```cpp
sort(v.begin(), v.end());                          // tri croissant
sort(v.begin(), v.end(), greater<int>());          // tri decroissant
reverse(v.begin(), v.end());                       // inverse
int mn = *min_element(v.begin(), v.end());         // minimum
int mx = *max_element(v.begin(), v.end());         // maximum
ll sum = accumulate(v.begin(), v.end(), 0LL);      // SOMME (0LL obligatoire !)
int c = count(v.begin(), v.end(), x);              // occurences de x
auto it = find(v.begin(), v.end(), x);             // premier x ou end()
// recherche binaire (TABLEAU TRIE OBLIGATOIRE) :
bool found = binary_search(v.begin(), v.end(), x);
auto lb = lower_bound(v.begin(), v.end(), x);      // premier >= x
auto ub = upper_bound(v.begin(), v.end(), x);      // premier > x
// dedoublonner (apres tri) :
sort(v.begin(), v.end());
v.erase(unique(v.begin(), v.end()), v.end());
```

---

## 2. STRING — chaine de caracteres

Header : `#include <string>` (deja dans `bits/stdc++.h`).

### Creation
```cpp
string s;                                // vide
string s2 = "hello";                     // depuis un littéral
string s3(5, 'a');                       // "aaaaa"
string s4 = s2.substr(1, 3);             // "ell" (pos, longueur)
```

### Acces / modification
```cpp
int n = s.size();                        // == s.length()
bool empty = s.empty();
char c = s[i];                           // i-ieme caractere
char first = s.front(), last = s.back();
s.push_back('x');                        // ajoute un char a la fin
s.pop_back();                            // retire le dernier
s += "world";                            // concatene
s.append(3, '!');                        // ajoute "!!!"
s.insert(pos, "abc");                    // insere a l'index pos
s.erase(pos, len);                       // supprime len chars depuis pos
s.clear();                               // vide
```

### Recherche
```cpp
size_t pos = s.find("sub");              // index du premier "sub", ou npos
bool found = (s.find("sub") != string::npos);
size_t rpos = s.rfind("sub");            // derniere occurence
size_t fpos = s.find_first_of("aeiou");  // premier caractere dans "aeiou"
```

### Conversion nombre <-> string
```cpp
int x = stoi("42");                      // string -> int
ll xl = stoll("42");                     // string -> long long
double d = stod("3.14");                 // string -> double
string s2 = to_string(42);               // int -> string
```

### Helpers copie-colle
```cpp
// trim : enleve espaces en debut/fin
string trim(const string& s){
    size_t a = s.find_first_not_of(" \t\r\n");
    size_t b = s.find_last_not_of(" \t\r\n");
    if(a == string::npos) return "";
    return s.substr(a, b - a + 1);
}

// split : decoupe par separateur
vector<string> split(const string& s, char delim){
    vector<string> tokens;
    stringstream ss(s);
    string item;
    while(getline(ss, item, delim)) tokens.push_back(item);
    return tokens;
}
```

---

## 3. MAP — tableau associatif cle -> valeur

`map` = ordonne (arbre rouge-noir), O(log n).  `unordered_map` = table de hachage, O(1) moyen.

### Creation & insertion
```cpp
map<string,int> m;
m["key"] = value;                        // insere ou ecrase (CREE si absent !)
m.insert({"key", value});                // insere (ecrase pas si existe)
m.insert_or_assign("key", value);        // insere ou ecrase
m.emplace("key", value);                 // construit sur place

unordered_map<string,int> um;
um["key"] = value;                       // idem pour unordered_map
```

### Acces (ATTENTION)
```cpp
int val = m.at("key");                   // valeur, lance si absent (SUR)
auto it = m.find("key");                 // iterateur, ou m.end() si absent
bool exists = (m.find("key") != m.end());
bool exists2 = m.count("key");           // 1 si present
int val2 = m["key"];                     // 0 par defaut si absent — CREA l'entree ! (PIEGE)
```

### Modification / suppression
```cpp
m.erase("key");                          // supprime par cle (retourne 0 ou 1)
m.erase(it);                             // supprime par iterateur
m.clear();                               // vide tout
m["key"] = newval;                       // met a jour
```

### Iteration (map = triee par cle)
```cpp
for(auto& [k, v] : m) cout << k << " = " << v << "\n";  // C++17
```

### Specifique map ordonnee
```cpp
auto it_lo = m.lower_bound("k");         // premiere cle >= "k"
auto it_hi = m.upper_bound("k");         // premiere cle > "k"
auto [fk, fv] = *m.begin();              // plus petite cle
auto [lk, lv] = *m.rbegin();             // plus grande cle
```

### Exemple : comptage de frequences
```cpp
string s = "banana";
map<char,int> f;
for(char c : s) f[c]++;                  // f['a']=3, f['b']=1, f['n']=2
cout << f['a'];                          // 3
```

### Exemple : compression de coordonnees
```cpp
vi a = {100, 5, 100, 7, 5};
vi b = a;
sort(b.begin(), b.end());
b.erase(unique(b.begin(), b.end()), b.end());
map<int,int> comp;
for(int i = 0; i < (int)b.size(); i++) comp[b[i]] = i;
for(int x : a) cout << comp[x] << " ";   // 2 0 2 1 0
```

---

## 4. SET — elements uniques tries

`set` = ordonne O(log n). `unordered_set` = hachage O(1) moyen.
**Pas d'operator[] ni d'at()** — utilise `find` / `count`.

```cpp
set<int> s;
s.insert(5);                             // insere (ignore si deja present)
bool present = (s.find(x) != s.end());   // x present ?
bool present2 = s.count(x);              // 1 si present
s.erase(x);                              // supprime la valeur x
for(int x : s) cout << x << " ";         // croissoant
// specifique set ordonne :
auto it_lo = s.lower_bound(x);           // premier >= x
auto it_hi = s.upper_bound(x);           // premier > x
int smallest = *s.begin();               // minimum
int largest  = *s.rbegin();              // maximum
```

Exemple : compter les valeurs distinctes
```cpp
vi a = {1, 2, 2, 3, 1, 4};
set<int> s(a.begin(), a.end());          // {1,2,3,4}
cout << s.size();                        // 4
```

---

## 5. Structures annexes (pile, file, deque, pair, tuple)

| Structure | Ordre | Operations principales |
|-----------|-------|------------------------|
| `stack<int>` | LIFO | `push`, `top`, `pop`, `empty`, `size` |
| `queue<int>` | FIFO | `push`, `front`, `back`, `pop`, `empty`, `size` |
| `deque<int>` | les deux bouts | `push_back`, `push_front`, `pop_back`, `pop_front`, `[i]` |
| `priority_queue<int>` | tas max (plus grand en haut) | `push`, `top`, `pop` |
| `priority_queue<int,vector<int>,greater<int>>` | tas min | idem, plus petit en haut |
| `pair<int,int>` | couple | `.first`, `.second` |
| `tuple<int,int,int>` | triple | `get<0>(t)`, `get<1>(t)`, ... |

```cpp
// pair
pii p(3, 5); int a = p.first, b = p.second;
vector<pii> vp = {{2,5},{1,3}};
sort(vp.begin(), vp.end());              // trie par first puis second

// min-heap (Dijkstra) : (distance, noeud)
priority_queue<pii, vector<pii>, greater<pii>> pq;
pq.push({0, 1});
auto [d, u] = pq.top(); pq.pop();

// BFS avec queue
queue<int> q;
q.push(start);
while(!q.empty()){
    int u = q.front(); q.pop();
    // ...
}
```

---

## 6. Tableau recapitulatif — quoi utiliser quand

| Besoin | Structure | Complexite principale |
|--------|-----------|----------------------|
| Tableau dynamique, indice | `vector` | accès O(1), push_back O(1) amorti |
| Chaine de caracteres | `string` |find/insert/erase O(n) |
| Cle -> valeur, ordonne | `map` | O(log n) |
| Cle -> valeur, rapide | `unordered_map` | O(1) moyen |
| Valeurs uniques, triees | `set` | O(log n) |
| Valeurs uniques, rapide | `unordered_set` | O(1) moyen |
| LIFO (retour arriere) | `stack` | O(1) |
| FIFO (BFS) | `queue` | O(1) |
| Les deux bouts | `deque` | O(1) |
| Plus grand / plus petit | `priority_queue` | O(log n) |
| Couple coordonnees | `pair` | O(1) |

---

## 7. Pieges a evitier (concours)

- [ ] `m["key"]` **cree** l'entree avec 0 si elle n'existe pas — utiliser `at()` ou `find()` si tu ne veux pas creer.
- [ ] `lower_bound`/`upper_bound`/`binary_search` exigent un **vector trie**.
- [ ] `accumulate` avec `0` (int) = depot possible — utiliser **`0LL`**.
- [ ] `v[i]` ne controle pas la borne — utiliser `v.at(i)` en debug si besoin.
- [ ] `endl` flush le buffer : lent. Utiliser `'\n'`.
- [ ] `set` et `map` n'ont **pas** d'`operator[]` (set) — `map` en a mais il cree.

---

Fichiers associes (dossier `cpp_snippets/`) : `vectors.cpp`, `strings.cpp`,
`maps.cpp`, `sets.cpp`, `containers_extra.cpp`, `algorithms.cpp` — copies prêtes à coller.
