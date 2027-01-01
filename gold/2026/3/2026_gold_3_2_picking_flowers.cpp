#include<iostream>
#include<vector>
#include<queue>
#include<utility>
#include<climits>
#include<algorithm>
using namespace std;

void solve() {
    int N, M, K, L;
    cin >> N >> M >> K >> L;
    vector<bool> s(N, false);
    for (int i = 0; i < K; i++) {
        int x;
        cin >> x;
        x--;
        s[x] = true;
    }
    vector<int> d(L);
    for (int i = 0; i < L; i++) {
        cin >> d[i];
        d[i]--;
    }
    vector<vector<int>> old_adj(N);
    for (int i = 0; i < M; i++) {
        int a, b;
        cin >> a >> b;
        a--;
        b--;
        old_adj[a].push_back(b);
        old_adj[b].push_back(a);
    }
    vector<int> dist(N, INT_MAX);
    queue<pair<int, int>> q;
    q.push({0, 0});
    while (!q.empty()) {
        pair<int, int> node = q.front();
        q.pop();
        if (node.second > dist[node.first]) {
            continue;
        }
        dist[node.first] = node.second;
        for (int child : old_adj[node.first]) {
            if (node.second + 1 >= dist[child]) {
                continue;
            }
            dist[child] = node.second + 1;
            q.push({child, node.second + 1});
        }
    }
    vector<vector<int>> adj(N);
    for (int i = 0; i < N; i++) {
        for (int j : old_adj[i]) {
            if (dist[j] == dist[i] + 1) {
                adj[i].push_back(j);
            }
        }
    }
    vector<int> dp1(N, INT_MIN);
    dp1[0] = 0;
    for (int i : adj[0]) {
        q.push({i, 0});
    }
    while (!q.empty()) {
        pair<int, int> node = q.front();
        q.pop();
        dp1[node.first] = max(dp1[node.first], dp1[node.second] + (int)s[node.first]);
        for (int child : adj[node.first]) {
            q.push({child, node.first});
        }
    }
    vector<int> dpd(N, INT_MIN);
    for (int i = 0; i < L; i++) {
        dpd[d[i]] = (int)s[d[i]];
    }
    vector<pair<int, int>> order(N);
    for (int i = 0; i < N; i++) {
        order[i].first = dist[i];
        order[i].second = i;
    }
    sort(order.begin(), order.end());
    for (int i = N - 1; i >= 0; i--) {
        for (int j : adj[order[i].second]) {
            dpd[order[i].second] = max(dpd[order[i].second], dpd[j] + (int)s[order[i].second]);
        }
    }
    for (int i = 1; i < N; i++) {
        if (dp1[i] == INT_MIN || dpd[i] == INT_MIN) {
            cout << '0';
            continue;
        }
        if (s[i]) {
            if (dp1[i] + dpd[i] - 1 == K) {
                cout << '1';
                continue;
            }
            else {
                cout << '0';
                continue;
            }
        }
        else {
            if (dp1[i] + dpd[i] == K) {
                cout << '1';
                continue;
            }
            else {
                cout << '0';
                continue;
            }
        }
    }
    cout << '\n';
}
int main() {
    int T;
    cin >> T;
    while (T--) {
        solve();
    }
    return 0;
}