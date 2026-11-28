# 13. Recursion & Backtracking

## 13.1 Simple recursion

```cpp
void solve(int i, int n){
    if(i == n){ /* base case */ return; }
    // do something
    solve(i + 1, n);
}
// call: solve(0, n);
```

## 13.2 Generate all subsets (power set)

```cpp
void subsets(int i, int n, const vi& a, vi& cur){
    if(i == n){
        // process cur
        return;
    }
    // exclude a[i]
    subsets(i + 1, n, a, cur);
    // include a[i]
    cur.push_back(a[i]);
    subsets(i + 1, n, a, cur);
    cur.pop_back();
}
```

## 13.3 Generate all permutations

```cpp
// Using STL (easiest):
sort(v.begin(), v.end());
do {
    // process v
} while(next_permutation(v.begin(), v.end()));

// Manual backtracking:
void permute(int i, vi& a){
    if(i == (int)a.size()){ /* process a */ return; }
    for(int j = i; j < (int)a.size(); j++){
        swap(a[i], a[j]);
        permute(i + 1, a);
        swap(a[i], a[j]);   // backtrack
    }
}
```

## 13.4 Combination sum (backtracking with pruning)

```cpp
void comb(int i, int target, const vi& a, vi& cur, vector<vi>& res){
    if(target == 0){ res.push_back(cur); return; }
    if(i == (int)a.size() || target < 0) return;
    // skip a[i]
    comb(i + 1, target, a, cur, res);
    // take a[i]
    cur.push_back(a[i]);
    comb(i, target - a[i], a, cur, res);   // i (not i+1) = unlimited reuse
    cur.pop_back();
}
```

## 13.5 N-Queens style (backtracking with validity check)

```cpp
bool ok(int row, int col, const vi& queens){
    for(int r = 0; r < row; r++){
        int c = queens[r];
        if(c == col) return false;
        if(abs(c - col) == row - r) return false;
    }
    return true;
}

void nqueens(int row, int n, vi& queens, vector<vi>& res){
    if(row == n){ res.push_back(queens); return; }
    for(int col = 0; col < n; col++){
        if(ok(row, col, queens)){
            queens[row] = col;
            nqueens(row + 1, n, queens, res);
        }
    }
}
```

## 13.6 Recursion tips

- Always have a base case that terminates.
- Pass by reference (`vi&`) to avoid copying; backtrack by undoing changes.
- For deep recursion (n > 1e4), consider iterative or increase stack (not portable on CF).
- Exponential = 2^n: feasible only for n <= ~20.

---
