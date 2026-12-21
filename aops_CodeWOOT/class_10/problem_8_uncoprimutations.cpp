#include<iostream>
#include<vector>
#include<algorithm>
#include<numeric>
using namespace std;

bool dfs(int node, int count, vector<vector<int>>& adj, vector<bool>& visited) {
    if (count == (int)adj.size()) {
        return true;
    }
    visited[node] = true;
    for (int child : adj[node]) {
        if (!visited[child]) {
            if (dfs(child, count + 1, adj, visited)) {
                return true;
            }
        }
    }
    visited[node] = false;
    return false;
}
void solve() {
    int a, b;
    cin >> a >> b;
    if (a == b) {
        cout << "POSSIBLE\n";
        return;
    }
    int n = b - a + 1;
    if ((n > 57) || (n < 17)) {
        cout << "IMPOSSIBLE\n";
        return;
    }
    vector<vector<int>> adj(n);
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            if (gcd(a + i, a + j) > 1) {
                adj[i].push_back(j);
                adj[j].push_back(i);
            }
        }
    }
    for (int i = 0; i < n; i++) {
        if (adj[i].size() == 0) {
            cout << "IMPOSSIBLE\n";
            return;
        }
    }
    int leave_count = 0;
    for (int i = 0; i < n; i++) {
        if (adj[i].size() == 1) {
            leave_count++;
            if (leave_count > 2) {
                cout << "IMPOSSIBLE\n";
                return;
            }
        }
    }
    for (int i = 0; i < n; i++) {
        sort(adj[i].begin(), adj[i].end(), [&](int a, int b) {return adj[a].size() < adj[b].size();});
    }
    vector<bool> visited(n, false);
    for (int i = 0; i < n; i++) {
        if (adj[i].size() == 1) {
            if (dfs(i, 1, adj, visited)) {
                cout << "POSSIBLE\n";
            }
            else {
                cout << "IMPOSSIBLE\n";
            }
            return;
        }
    }
    if (dfs(0, 1, adj, visited)) {
        cout << "POSSIBLE\n";
    }
    else {
        cout << "IMPOSSIBLE\n";
    }
}
int main() {
    int Q;
    cin >> Q;
    while (Q--) {
        solve();
    }
    return 0;
}