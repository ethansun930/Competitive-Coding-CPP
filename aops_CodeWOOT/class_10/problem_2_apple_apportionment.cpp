#include<iostream>
#include<vector>
using namespace std;

vector<long long> factorials(300000, 0);
long long mod_pow(long long a, long long b) {
    if (b == 0) {
        return 1;
    }
    long long recur = mod_pow(a, b/2);
    if (b%2 == 0) {
        return (recur * recur)%1000000007;
    }
    else {
        return (((recur * recur)%1000000007) * a)%1000000007;
    }
}
void solve() {
    long long A, H, L;
    cin >> A >> H >> L;
    A -= H * L;
    cout << (factorials[A + H - 1] * mod_pow((factorials[H - 1] * factorials[A])%1000000007, 1000000005))%1000000007 << '\n';
}
int main() {
    factorials[0] = 1;
    for (long long i = 1; i < 300000; i++) {
        factorials[i] = (factorials[i - 1] * i)%1000000007;
    }
    int T;
    cin >> T;
    while (T--) {
        solve();
    }
}