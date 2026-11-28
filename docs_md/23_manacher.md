# 23. Manacher's Algorithm — Longest Palindromic Substring

Finds all palindromic substrings (odd and even length) centered at every position in O(n). Useful for palindrome-related string problems.

## When to use

- Longest palindromic substring.
- Count palindromic substrings.
- Check if a substring is a palindrome in O(1) after O(n) preprocessing.

## Manacher (odd + even lengths combined)

```cpp
// Returns vector pal where pal[i] = radius of palindrome
//   i even  -> centered at str[i/2] (odd-length palindrome)
//   i odd   -> centered between str[i/2] and str[i/2+1] (even-length)
// pal[i] counts characters on ONE side including center (odd) or half-length (even)
vector<int> manacher(const string& s){
    int n = (int)s.size();
    string t = "$";              // sentinels to avoid bounds checks
    for(char c : s){ t += c; t += "$"; }
    int m = (int)t.size();
    vector<int> pal(m, 0);
    int c = 0, r = 0;            // center and right edge of rightmost palindrome
    for(int i = 1; i < m - 1; i++){
        int mirr = 2 * c - i;
        if(i < r) pal[i] = min(r - i, pal[mirr]);
        while(t[i + pal[i] + 1] == t[i - pal[i] - 1]) pal[i]++;
        if(i + pal[i] > r){ c = i; r = i + pal[i]; }
    }
    return pal;
}

// Longest palindromic substring length:
int longestPalindrome(const string& s){
    auto pal = manacher(s);
    int best = 0;
    for(int i = 1; i + 1 < (int)pal.size(); i += 2){
        // odd-length palindrome centered at a character
        best = max(best, pal[i] * 2 + 1);
    }
    for(int i = 2; i + 1 < (int)pal.size(); i += 2){
        // even-length palindrome between characters
        best = max(best, pal[i] * 2);
    }
    return best;
}
```

## Pitfalls

- Sentinels (`$`) at both ends and between characters prevent bounds-checking in the expansion loop.
- `pal[i]` is the "radius" — for odd center at i, palindrome spans [i - pal[i], i + pal[i]] in the transformed string.
- Complexity O(n) because the right edge `r` only moves forward.

---
