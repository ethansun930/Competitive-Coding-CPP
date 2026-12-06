#include<iostream>
#include<vector>
#include<algorithm>
#include<iomanip>
using namespace std;

long double power(long double a, long long b) {
    if (b == 0) {
        return 1;
    }
    long double recur = power(a, b/2);
    if (b%2 == 0) {
        return recur * recur;
    }
    else {
        return recur * recur * a;
    }
}
void solve() {
    long long Rp, Cp, Rg, Cg;
    cin >> Rp >> Cp >> Rg >> Cg;
    long double divide = power(0.5, Rp * Cp);
    long double ans = 0;
    for (long long k = 1; k <= min(Rg/Rp, Cg/Cp); k++) {
        ans += power(divide, k * k) * (Rg - k * Rp + 1) * (Cg - k * Cp + 1);
    }
    cout << fixed << setprecision(9) << ans << '\n';
    string S;
    for (long long i = 0; i < Rp; i++) {
        cin >> S;
    }
}
int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int T;
    cin >> T;
    while (T--) {
        solve();
    }
    return 0;
}