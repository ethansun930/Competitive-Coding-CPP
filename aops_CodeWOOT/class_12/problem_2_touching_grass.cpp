#include<iostream>
#include<algorithm>
#include<vector>
#include<set>
using namespace std;

long double curr_x;
struct Seg {
    long double x1, y1, x2, y2;
    int id;
};
struct Point {
    long double x, y;
    int side;
    int id;
    bool operator<(const Point& other) const {
        if (x == other.x) {
            if (side == other.side) {
                if (y == other.y) {
                    return id < other.id;
                }
                return y < other.y;
            }
            return side < other.side; 
        }
        return x < other.x;
    }
};
long double eval_y(const Seg& s) {
    if (s.x1 != s.x2) {
        return ((s.y1 - s.y2) * curr_x + s.y2 * s.x1 - s.y1 * s.x2)/(s.x1 - s.x2);
    }
    return s.y1;
}
int cross(const Point& a, const Point& b, const Point& c) {
    long double ans = (b.x - a.x) * (c.y - a.y) - (b.y - a.y) * (c.x - a.x);
    if (ans == 0) {
        return 0;
    }
    if (ans > 0) {
        return 1;
    }
    return -1;
}
struct Line_Comp {
    bool operator() (const Seg& a, const Seg& b) const {
        if (abs(eval_y(a) - eval_y(b)) < 1e-11) {
            return a.id < b.id;
        }
        return eval_y(a) < eval_y(b);
    }
};
bool intersect(const Seg& a, const Seg& b) {
    if (a.x1 > b.x2 || b.x1 > a.x2 || min(a.y1, a.y2) > max(b.y1, b.y2) || max(a.y1, a.y2) < min(b.y1, b.y2)) {
        return false;
    }
    int c1 = cross({b.x1, b.y1, 0, 0}, {b.x2, b.y2, 0, 0}, {a.x1, a.y1, 0, 0});
    int c2 = cross({b.x1, b.y1, 0, 0}, {b.x2, b.y2, 0, 0}, {a.x2, a.y2, 0, 0});
    int c3 = cross({a.x1, a.y1, 0, 0}, {a.x2, a.y2, 0, 0}, {b.x1, b.y1, 0, 0});
    int c4 = cross({a.x1, a.y1, 0, 0}, {a.x2, a.y2, 0, 0}, {b.x2, b.y2, 0, 0});
    return (c1 != c2 || c1 == 0 || c2 == 0) && (c3 != c4 || c3 == 0 || c4 == 0);
}
void solve() {
    int N;
    cin >> N;
    vector<Seg> segments(N);
    vector<Point> points(2 * N);
    for (int i = 0; i < N; i++) {
        cin >> segments[i].x1 >> segments[i].y1 >> segments[i].x2 >> segments[i].y2;
        if (segments[i].x1 > segments[i].x2) {
            swap(segments[i].x1, segments[i].x2);
            swap(segments[i].y1, segments[i].y2);
        }
        else if (segments[i].x1 == segments[i].x2 && segments[i].y1 > segments[i].y2) {
            swap(segments[i].y1, segments[i].y2);
        }
        segments[i].id = i;
        points[2 * i] = {segments[i].x1, segments[i].y1, 0, i};
        points[2 * i + 1] = {segments[i].x2, segments[i].y2, 1, i};
    }
    sort(points.begin(), points.end());
    set<Seg, Line_Comp> active;
    vector<set<Seg, Line_Comp>::iterator> iterators(N);
    for (int i = 0; i < 2 * N; i++) {
        curr_x = points[i].x;
        if (points[i].side == 0) {
            auto pos = active.insert(segments[points[i].id]).first;
            iterators[points[i].id] = pos;
            if (next(pos) != active.end()) {
                if (intersect(*pos, *next(pos))) {
                    cout << "BAD LUCK\n";
                    return;
                }
            }
            if (pos != active.begin()) {
                if (intersect(*pos, *prev(pos))) {
                    cout << "BAD LUCK\n";
                    return;
                }
            }
        }
        else {
            auto pos = iterators[points[i].id];
            if (next(pos) != active.end() && pos != active.begin() && intersect(*prev(pos), *next(pos))) {
                cout << "BAD LUCK\n";
                return;
            }
            active.erase(pos);
        }
    }
    cout << "GOOD LUCK\n";
}
int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int T;
    cin >> T;
    while (T--) {
        solve();
    }
    return 0;
}