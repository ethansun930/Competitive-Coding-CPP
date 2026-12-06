#include<iostream>
#include<vector>
#include<algorithm>
#include<iomanip>
using namespace std;

int main() {
    int N;
    cin >> N;
    vector<double> P(2 * N, 0);
    for (int i = 0; i < 2 * N; i++) {
        cin >> P[i];
    }
    sort(P.begin(), P.end());
    double ans = 1;
    for (int i = 0; i < N; i++) {
        ans *= (1 - (P[i] * P[2 * N - 1 - i]));
    }
    cout << fixed << setprecision(9) << ans << '\n';
    return 0;
}