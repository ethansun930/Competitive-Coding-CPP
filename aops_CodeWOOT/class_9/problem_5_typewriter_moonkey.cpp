#include<iostream>
#include<vector>
#include<string>
#include<cmath>
#include<climits>
#include<iomanip>
#include<algorithm>
using namespace std;

void solve() {
    int N, X;
    string W;
    cin >> N >> W >> X;
    double P[26];
    for (int i = 0; i < 26; i++) {
        cin >> P[i];
    }
    int len_w = W.length();
    double p = 1;
    for (int i = 0; i < len_w; i++) {
        p *= P[W[i] - 'A'];
    }
    int l = len_w - 1 + ceil(N/p - 0.00001);
    if (X == 1) {
        cout <<  l << '\n';
        return;
    }
    vector<vector<int>> next_s(len_w + 1, vector<int>(26));
    for (int i = 0; i <= len_w; i++) {
        for (int j = 0; j < 26; j++) {
            char ch = j + 'A';
            string curr = W.substr(0, i) + ch;
            for (int k = min(len_w, i + 1); k >= 0; k--) {
                if (curr.substr(i + 1 - k) == W.substr(0, k)) {
                    next_s[i][j] = k;
                    break;
                }
            }
        }
    }
    vector<vector<double>> dp(len_w + 1, vector<double>(N + 2, 0));
    dp[0][0] = 1;
    for (int i = 0; i < l; i++) {
        vector<vector<double>> new_dp(len_w + 1, vector<double>(N + 2, 0));
        for (int i = 0; i <= len_w; i++) {
            for (int j = 0; j <= N; j++) {
                for (int k = 0; k < 26; k++) {
                    if (next_s[i][k] == len_w) {
                        new_dp[next_s[i][k]][j + 1] += dp[i][j] * P[k];
                    }
                    else {
                        new_dp[next_s[i][k]][j] += dp[i][j] * P[k];
                    }
                }
            }
        }
        swap(dp, new_dp);
    }
    double ans = 0;
    for (int i = 0; i <= len_w; i++) {
        ans += dp[i][N];
    }
    cout << fixed << setprecision(9) << ans << '\n';
}
int main() {
    int T;
    cin >> T;
    while (T--) {
        solve();
    }
    return 0;
}