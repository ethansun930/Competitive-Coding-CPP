#include<iostream>
#include<vector>
#include<iomanip>
#include<algorithm>
using namespace std;

void solve() {
    int N, K;
    cin >> N >> K;
    vector<double> P(N);
    for (int i = 0; i < N; i++) {
        cin >> P[i];
    }
    sort(P.begin(), P.end());
    vector<vector<double>> forward_dp(N + 1, vector<double>(K/2 + 1, 0.0));
    forward_dp[0][0] = 1.0;
    for (int i = 1; i <= N; i++) {
        forward_dp[i][0] = forward_dp[i - 1][0] * P[i - 1];
        for (int j = 1; j <= K/2; j++) {
            forward_dp[i][j] = forward_dp[i - 1][j] * P[i - 1] + forward_dp[i - 1][j - 1] * (1 - P[i - 1]);
        }
    }
    vector<vector<double>> back_dp(N + 1, vector<double>(K/2 + 1, 0.0));
    back_dp[0][0] = 1.0;
    for (int i = 1; i <= N; i++) {
        back_dp[i][0] = back_dp[i - 1][0] * P[N - i];
        for (int j = 1; j <= K/2; j++) {
            back_dp[i][j] = back_dp[i - 1][j] * P[N - i] + back_dp[i - 1][j - 1] * (1 - P[N - i]);
        }
    }
    double ans = 0.0;
    for (int i = 0; i <= K; i++) {
        double curr = 0;
        for (int j = 0; j <= K/2; j++) {
            curr += forward_dp[i][j] * back_dp[K - i][K/2 - j];
        }
        ans = max(ans, curr);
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