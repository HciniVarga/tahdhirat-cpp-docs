# 14. Bit Manipulation

Essential for masks, subsets, and low-level tricks.

## 14.1 Basic operations

```cpp
int x = 13;  // 1101
x & (1 << i);            // test bit i
x | (1 << i);            // set bit i
x & ~(1 << i);           // clear bit i
x ^ (1 << i);            // toggle bit i
x & -x;                  // lowest set bit (e.g. 12 -> 4)
x & (x - 1);             // clear lowest set bit
__builtin_popcount(x);   // number of set bits (int)
__builtin_popcountll(x); // for long long
__builtin_ctz(x);        // count trailing zeros
__builtin_clz(x);        // count leading zeros
```

## 14.2 Iterate all submasks of mask

```cpp
for(int sub = mask; ; sub = (sub - 1) & mask){
    // process sub
    if(sub == 0) break;
}
// includes mask and 0
```

## 14.3 Iterate all subsets of size k (Gosper's hack)

```cpp
int comb = (1 << k) - 1;
while(comb < (1 << n)){
    // process comb
    int x = comb & -comb, y = comb + x;
    comb = ((comb & ~y) / x >> 1) | y;
}
```

## 14.4 Bitmask DP template (n <= 20)

```cpp
int dp[1 << n];
dp[0] = 0;
for(int mask = 0; mask < (1 << n); mask++){
    for(int i = 0; i < n; i++){
        if(!(mask & (1 << i))){
            int nmask = mask | (1 << i);
            dp[nmask] = max(dp[nmask], dp[mask] + value(mask, i));
        }
    }
}
```

## 14.5 Parity / XOR tricks

```cpp
x ^ x = 0;                      // XOR self = 0
x ^ 0 = x;
a ^ b ^ b = a;                  // cancel pairs
// Find missing number: XOR all indices and all values
```

## 14.6 Example: check if power of two

```cpp
bool isPow2(int x){ return x > 0 && (x & (x - 1)) == 0; }
```

---
