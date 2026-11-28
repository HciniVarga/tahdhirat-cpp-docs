// ============================================================================
// SWEEP LINE — RECTANGLE UNION AREA — copy-paste ready
// Axis-aligned rectangles, O(n log n)
// ============================================================================

#include <bits/stdc++.h>
using namespace std;
using ld = long double;

struct Rect { ld x1, y1, x2, y2; };

struct Event {
    ld x;
    int type;   // 0 = start (left edge), 1 = end (right edge)
    ld y1, y2;
    bool operator<(const Event& o) const { return x < o.x; }
};

ld rectangleUnionArea(vector<Rect>& rects){
    vector<Event> events;
    for(auto& r : rects){
        events.push_back({r.x1, 0, r.y1, r.y2});
        events.push_back({r.x2, 1, r.y1, r.y2});
    }
    sort(events.begin(), events.end());

    map<ld,int> activeY;   // y -> net count
    ld prevX = events.empty() ? 0 : events[0].x;
    ld area = 0;

    auto activeHeight = [&](){
        ld h = 0, curY = -1e18; int cnt = 0;
        for(auto& [y, delta] : activeY){
            if(cnt > 0) h += y - curY;
            cnt += delta;
            curY = y;
        }
        return h;
    };

    for(auto& e : events){
        if(!activeY.empty()){
            ld width = e.x - prevX;
            area += width * activeHeight();
        }
        if(e.type == 0){ activeY[e.y1]++; activeY[e.y2]--; }
        else             { activeY[e.y1]--; activeY[e.y2]++; }
        if(activeY[e.y1] == 0) activeY.erase(e.y1);
        if(activeY[e.y2] == 0) activeY.erase(e.y2);
        prevX = e.x;
    }
    return area;
}

// ============================================================================

void solve(){
    vector<Rect> rects = {
        {0, 0, 2, 2},
        {1, 1, 3, 3},
        {2, 0, 4, 1}
    };
    cout << "union area = " << rectangleUnionArea(rects) << '\n';  // 8
}

int main(){
    ios::sync_with_stdio(false); cin.tie(nullptr);
    solve();
    return 0;
}
