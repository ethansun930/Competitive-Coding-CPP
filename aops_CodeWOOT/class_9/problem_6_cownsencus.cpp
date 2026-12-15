#include<iostream>
#include<vector>
#include<iomanip>
using namespace std;

int main() {
    int N, M;
    cin >> N >> M;
    vector<int> deg(N);
    for (int i = 0; i < M; i++) {
        int u, v;
        cin >> u >> v;
        deg[u - 1]++;
        deg[v - 1]++;
    }
    double ans = 0;
    for (int i = 0; i < N; i++ ) {
        char p;
        cin >> p;
        if (p == 'A') {
            ans += deg[i];
        }
    }
    ans /= 2 * M;
    cout << fixed << setprecision(9) << ans << '\n';
    return 0;
}