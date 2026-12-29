#include<iostream>
#include<vector>
using namespace std;

int main() {
    int K, W;
    cin >> K >> W;
    vector<int> D(K);
    for (int i = 0; i < K; i++) {
        int x;
        cin >> x;
        x--;
        D[x] = i;
    }
    vector<int> N(K);
    for (int i = 0; i < K; i++) {
        cin >> N[i];
        N[i]--;
    }
    vector<int> A(K);
    for (int i = 0; i < K; i++) {
        A[i] = N[D[i]];
    }
    if (W == 0) {
        vector<bool> visited(K, false);
        int ans = 2 * K;
        for (int i = 0; i < K; i++) {
            if (visited[i]) {
                continue;
            }
            visited[i] = true;
            int curr = A[i];
            while (curr != i) {
                visited[curr] = true;
                curr = A[curr];
            }
            ans -= 2;
        }
        cout << ans << '\n';
    }
    else {
        vector<bool> visited(K, false);
        long long ans = 0;
        for (int i = 0; i < K; i++) {
            if (visited[i]) {
                continue;
            }
            visited[i] = true;
            int curr = A[i];
            long long length = 1;
            while (curr != i) {
                visited[curr] = true;
                curr = A[curr];
                length++;
            }
            ans += length/2;
        }
        cout << 2 * ans * (K - ans) << '\n';
    }
    return 0;
}