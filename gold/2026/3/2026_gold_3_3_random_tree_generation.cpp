#include<iostream>
#include<vector>
using namespace std;

vector<long long> inverses;
long long ans = 1;
long long power(long long a, int b) {
    if (b == 0) {
        return 1;
    }
    long long recur = power(a, b/2);
    if (b%2 == 0) {
        return ((recur * recur)%1000000007);
    }
    return ((((recur * recur)%1000000007) * a)%1000000007);
}
void DFS(int node, int parent, vector<vector<int>>& adj, vector<long long>& sizes) {
    for (int child : adj[node]) {
        if (child == parent) {
            continue;
        }
        DFS(child, node, adj, sizes);
        sizes[node] += sizes[child];
    }
}
void rDFS(int node, int parent, long long parent_val, vector<long long>& sizes, vector<vector<int>>& adj) {
    long long node_val = (parent_val * inverses[((long long)adj.size() - sizes[node])])%1000000007 * sizes[node];
    node_val %= 1000000007;
    ans += node_val;
    ans %= 1000000007;
    for (int child : adj[node]) {
        if (child == parent) {
            continue;
        }
        rDFS(child, node, node_val, sizes, adj);
    }
}
void solve() {
    inverses.clear();
    int N;
    cin >> N;
    vector<vector<int>> adj(N);
    for (int i = 0; i < N - 1; i++) {
        int a, b;
        cin >> a >> b;
        a--;
        b--;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }
    for (int i = 0; i <= N; i++) {
        inverses.push_back(power((long long)i, 1000000005));
    }
    vector<long long> sizes(N, 1);
    DFS(0, -1, adj, sizes);
    long long first = 1;
    for (int i = 0; i < N; i++) {
        first *= inverses[sizes[i]];
        first %= 1000000007;
    }
    ans = first;
    for (int i : adj[0]) {
        rDFS(i, 0, first, sizes, adj);
    }
    for (int i = 1; i < N; i++) {
        ans *= inverses[i];
        ans %= 1000000007;
    }
    cout << ans << '\n';
}
int main() {
    int T;
    cin >> T;
    while (T--) {
        solve();
    }
    return 0;
}