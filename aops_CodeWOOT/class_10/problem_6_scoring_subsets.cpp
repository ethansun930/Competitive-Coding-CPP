#include<iostream>
#include<vector>
using namespace std;

int main() {
    int N, Q;
    cin >> N >> Q;
    vector<int> spf(N + 1, 0);
    spf[1] = 1;
    for (int i = 2; i <= N; i++) {
        if (spf[i] == 0) {
            for (int j = 1; i * j <= N; j++) {
                if (spf[i * j] == 0) {
                    spf[i * j] = i;
                }
            }
        }
    }
    vector<int> lpd(N + 1, 0);
    for (int i = 2; i <= N; i++) {
        lpd[i] = i/spf[i];
    }
    vector<int> counts(N + 1, 0);
    for (int i = 1; i <= N; i++) {
        counts[lpd[i]]++;
    }
    vector<int> ans(N + 1, 0);
    int curr = 0;
    int idx = 0;
    for (int i = 0; i <= N; i++) {
        if (curr >= i) {
            ans[i] = idx - 1;
        }
        else {
            curr += counts[idx];
            idx++;
            ans[i] = idx - 1;
        }
    }
    for (int q = 0; q < Q - 1; q++) {
        int b;
        cin >> b;
        cout << ans[b] << ' ';
    }
    int b;
    cin >> b;
    cout << ans[b] << '\n';
    return 0;
}