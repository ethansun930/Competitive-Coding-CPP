#include<iostream>
#include<iomanip>
using namespace std;

int main() {
    int C;
    cin >> C;
    double val[13] = {0};
    double w[13] = {0};
    for (int i = 2; i <= 12; i++) {
        w[i] = 6 - abs(7 - i);
    }
    double ans = 1;
    for (int i = 1; i <= C; i++) {
        double best = 0;
        int at = 0;
        for (int j = 2; j <= 12; j++) {
            if ((w[j]/(val[j] + 1)) > best) {
                at = j;
                best = w[j]/(val[j] + 1);
            }
        }
        ans *= best;
        ans *= i;
        ans /= 36;
        val[at]++;
    }
    cout << fixed << setprecision(9) << ans << '\n';
    return 0;
}