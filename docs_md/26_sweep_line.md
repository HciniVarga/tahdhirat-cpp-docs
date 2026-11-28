# 26. Sweep Line — Rectangle Union & 2D Geometry

Turns a 2D geometric problem into a 1D event stream. Sorts events and maintains an active structure (Fenwick / set / map). Essential for rectangle-union and segment-intersection problems.

## When to use

- Area of union of axis-aligned rectangles.
- Count intersection points of orthogonal segments.
- Any 2D problem reducible to "sweep a line, maintain active set".

## Rectangle union area (sweep + Fenwick, O(n log n))

```cpp
// Axis-aligned rectangles: (x1, y1) bottom-left, (x2, y2) top-right.
// Returns total area of union.
struct Event {
    double x;
    int type;   // 0 = rectangle starts (left edge), 1 = ends (right edge)
    double y1, y2;
    bool operator<(const Event& o) const { return x < o.x; }
};

double rectangleUnionArea(vector<tuple<double,double,double,double>>& rects){
    vector<Event> events;
    for(auto& [x1, y1, x2, y2] : rects){
        events.push_back({x1, 0, y1, y2});
        events.push_back({x2, 1, y1, y2});
    }
    sort(events.begin(), events.end());

    // Coordinate-compress y-intervals (use map of y -> count for active heights)
    // Simpler: track active y-intervals with a map of y -> delta
    map<double,int> activeY;   // y -> net count of active intervals starting/ending
    double prevX = events[0].x;
    double area = 0;

    auto activeHeight = [&](){
        double h = 0, curY = -1e18, cnt = 0;
        for(auto& [y, delta] : activeY){
            if(cnt > 0) h += y - curY;
            cnt += delta;
            curY = y;
        }
        return h;
    };

    for(auto& e : events){
        if(!activeY.empty()){
            double width = e.x - prevX;
            area += width * activeHeight();
        }
        if(e.type == 0){
            activeY[e.y1]++; activeY[e.y2]--;
        } else {
            activeY[e.y1]--; activeY[e.y2]++;
        }
        // cleanup zero-count entries
        if(activeY[e.y1] == 0) activeY.erase(e.y1);
        if(activeY[e.y2] == 0) activeY.erase(e.y2);
        prevX = e.x;
    }
    return area;
}
```

## Pitfalls

- Event ordering matters: process all events at the same x before computing area at that x (or handle ties carefully).
- Coordinate compression is often needed for large coordinate ranges; the map-based version above handles it implicitly but is O(n log n) with larger constant.
- For segment-intersection counting, use a Fenwick tree over compressed y-coordinates as the active structure.

---
