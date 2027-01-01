#include<iostream>
#include<vector>
#include<utility>
#include<algorithm>
using namespace std;

long long cross(pair<int, int> a, pair<int, int> b, pair<int, int> c) {
    return (long long)(b.first - a.first) * (long long)(c.second - a.second) - (long long)(b.second - a.second) * (long long)(c.first - a.first);
}
int main() {
    int N;
    cin >> N;
    vector<pair<int, int>> points(N);
    for (int i = 0; i < N; i++) {
        cin >> points[i].first >> points[i].second;
    }
    sort(points.begin(), points.end());
    vector<pair<int, int>> s;
    for (int i = 0; i < N; i++) {
        while ((int)s.size() >= 2 && cross(s[s.size() - 2], s.back(), points[i]) < 0) {
            s.pop_back();
        }
        s.push_back(points[i]);
    }
    int lower_size = s.size();
    s.clear();
    for (int i = N - 1; i >= 0; i--) {
        while ((int)s.size() >= 2 && cross(s[s.size() - 2], s.back(), points[i]) < 0) {
            s.pop_back();
        }
        s.push_back(points[i]);
    }
    cout << 2 * N - (int)s.size() - lower_size << '\n';
    return 0;
}