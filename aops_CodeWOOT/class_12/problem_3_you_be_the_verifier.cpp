#include<iostream>
#include<vector>
#include<set>
#include<utility>
using namespace std;

struct Comp {
    bool operator() (const pair<pair<long long, long long>, int>& a, const pair<pair<long long, long long>, int>& b) const {
        return (__int128)a.first.first * b.first.second < (__int128)a.first.second * b.first.first;
    }
};
int main() {
    int N;
    cin >> N;
    vector<pair<long long, long long>> points(N);
    for (int i = 0; i < N; i++) {
        cin >> points[i].first >> points[i].second;
    }
    for (int i = 0; i < N; i++) {
        set<pair<pair<long long, long long>, int>, Comp> curr;
        pair<int, int> best = {N, N};
        for (int j = i + 1; j < N; j++) {
            if (j == i) {
                continue;
            }
            long long dx = points[i].first - points[j].first;
            long long dy = points[i].second - points[j].second;
            if (dx < 0 || (dx == 0 && dy < 0)) {
                dx = -dx;
                dy = -dy;
            }
            auto it = curr.find({{dx, dy}, j});
            if (it != curr.end()) {
                best = min(best, {it->second, j});
            }
            else {
                curr.insert({{dx, dy}, j});
            }
        }
        if (best.first < N) {
            cout << i + 1 << ' ' << best.first + 1 << ' ' << best.second + 1 << '\n';
            return 0;
        }
    }
    cout << "OK" << '\n';
    return 0;
}