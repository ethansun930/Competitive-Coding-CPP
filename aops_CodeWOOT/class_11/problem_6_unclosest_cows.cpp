#include<iostream>
#include<vector>
#include<algorithm>
using namespace std;

long long dist(pair<long long, long long> a, pair<long long, long long> b) {
    long long dx = a.first - b.first;
    long long dy = a.second - b.second;
    return dx * dx + dy * dy;
}
int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int N;
    cin >> N;
    int ext[8] = {0};
    vector<pair<long long, long long>> points(N);
    for (int i = 0; i < N; i++) {
        cin >> points[i].first >> points[i].second;
        if (points[i].first < points[ext[0]].first) {
            ext[0] = i;
        }
        if (points[i].first > points[ext[1]].first) {
            ext[1] = i;
        }
        if (points[i].second < points[ext[2]].second) {
            ext[2] = i;
        }
        if (points[i].second > points[ext[3]].second) {
            ext[3] = i;
        }
        if (points[i].first + points[i].second < points[ext[4]].first + points[ext[4]].second) {
            ext[4] = i;
        }
        if (points[i].first + points[i].second > points[ext[5]].first + points[ext[5]].second) {
            ext[5] = i;
        }
        if (points[i].first - points[i].second < points[ext[6]].first - points[ext[6]].second) {
            ext[6] = i;
        }
        if (points[i].first - points[i].second > points[ext[7]].first - points[ext[7]].second) {
            ext[7] = i;
        }
    }
    long long min_x = points[ext[0]].first;
    long long max_x = points[ext[1]].first;
    long long min_y = points[ext[2]].second;
    long long max_y = points[ext[3]].second;
    long long min_s = points[ext[4]].first + points[ext[4]].second;
    long long max_s = points[ext[5]].first + points[ext[5]].second;
    long long min_d = points[ext[6]].first - points[ext[6]].second;
    long long max_d = points[ext[7]].first - points[ext[7]].second;
    long long ans = 0;
    for (int i = 0; i < 8; i++) {
        for (int j = i + 1; j < 8; j++) {
            ans = max(ans, dist(points[ext[i]], points[ext[j]]));
        }
    }
    vector<pair<long long, long long>> candidates;
    for (int i = 0; i < N; i++) {
        long long maximum = 0;
        pair<long long, long long> corners[8] = {{min_x, min_s - min_x}, {min_x, min_x - min_d}, {max_x, max_s - max_x}, {max_x, max_x - max_d}, {min_s - min_y, min_y}, {min_y + max_d, min_y}, {max_s - max_y, max_y}, {max_y + min_d, max_y}};
        for (int j = 0; j < 8; j++) {
            maximum = max(maximum, dist(corners[j], points[i]));
        }
        if (maximum > ans) {
            candidates.push_back(points[i]);
        }
    }
    int siz = candidates.size();
    for (int i = 0; i < siz; i++) {
        for (int j = i + 1; j < siz; j++) {
            ans = max(ans, dist(candidates[i], candidates[j]));
        }
    }
    cout << ans << '\n';
    return 0;
}