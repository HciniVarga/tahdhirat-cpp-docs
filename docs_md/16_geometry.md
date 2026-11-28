# 16. Geometry Basics

Rare in CF but appears. Use `long double` for precision.

## 16.1 Point struct

```cpp
using ld = long double;
const ld EPS = 1e-9;

struct Pt {
    ld x, y;
    Pt operator+(const Pt& o) const { return {x + o.x, y + o.y}; }
    Pt operator-(const Pt& o) const { return {x - o.x, y - o.y}; }
    Pt operator*(ld k) const { return {x * k, y * k}; }
    ld dot(const Pt& o) const { return x * o.x + y * o.y; }
    ld cross(const Pt& o) const { return x * o.y - y * o.x; }
    ld dist2() const { return x * x + y * y; }
    ld dist() const { return sqrtl(dist2()); }
    bool operator==(const Pt& o) const {
        return fabsl(x - o.x) < EPS && fabsl(y - o.y) < EPS;
    }
};
```

## 16.2 Orientation / cross product

```cpp
// cross(O, A, B) > 0 => counter-clockwise turn
ld cross(const Pt& O, const Pt& A, const Pt& B){
    return (A - O).cross(B - O);
}
```

## 16.3 Distance between two points

```cpp
ld dist(const Pt& a, const Pt& b){
    return (a - b).dist();
}
```

## 16.4 Convex hull (Monotone chain, O(n log n))

```cpp
vector<Pt> convexHull(vector<Pt> pts){
    sort(pts.begin(), pts.end(), [](const Pt& a, const Pt& b){
        return a.x < b.x || (a.x == b.x && a.y < b.y);
    });
    vector<Pt> h(2 * pts.size());
    int k = 0;
    // lower hull
    for(int i = 0; i < (int)pts.size(); i++){
        while(k >= 2 && cross(h[k-2], h[k-1], pts[i]) <= 0) k--;
        h[k++] = pts[i];
    }
    // upper hull
    int lower = k + 1;
    for(int i = (int)pts.size() - 2; i >= 0; i--){
        while(k >= lower && cross(h[k-2], h[k-1], pts[i]) <= 0) k--;
        h[k++] = pts[i];
    }
    h.resize(k - 1);
    return h;
}
```

---
