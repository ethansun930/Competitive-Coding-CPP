#include<iostream>
#include<algorithm>
#include<vector>
#include<set>
using namespace std;

struct Point {
    long long x, y;
}
struct Line {
    Point a, b;
}
long long cross(Point a, Point b, Point c) {
    return (b.x - a.x) * (c.y - a.y) - (b.y - a.y) * (c.x - a.x);
}
void solve() {
    int N;
    cin >> N;
    vector<Line> lines(N);
    for (int i = 0; i < N; i++) {
        cin >> lines[i].a.x >> lines[i].a.y; >> lines[i].b.x >> lines[i].b.y;
    }
    set<
}
int main() {
    int T;
    cin >> T;
    while (T--) {
        solve();
    }
    return 0;
}