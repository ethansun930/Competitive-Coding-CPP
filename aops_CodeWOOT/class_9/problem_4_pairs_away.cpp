#include<iostream>
#include<vector>
#include<iomanip>
using namespace std;

double power(double a, int b) {
    if (b == 0) {
        return 1;
    }
    double recur = power(a, b/2);
    if (b % 2 == 0) {
        return recur * recur;
    }
    else {
        return recur * recur * a;
    }
}
int main() {
    double N, K;
    cin >> N >> K;
    double ans = K * (1 - power((K - 2)/K, N))/2;
    cout << fixed << setprecision(2) << ans << '\n';
    return 0;
}j