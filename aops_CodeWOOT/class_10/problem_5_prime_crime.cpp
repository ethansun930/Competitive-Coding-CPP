#include<iostream>
#include<vector>
#include<algorithm>
using namespace std;

void solve() {
    int N;
    cin >> N;
    vector<long long> p(N);
    vector<long long> c(N);
    long long sum = 0;
    long long amount = 0;
    for (int i = 0; i < N; i++) {
        cin >> p[i] >> c[i];
        sum += p[i] * c[i];
        amount += c[i];
    }
    for (long long i = 2; i <= min(sum - 2, (long long)30000); i++) {
        long long v = sum - i;
        long long factor_sum = 0;
        long long used = 0;
        for (int j = 0; j < N; j++) {
            long long count = 0;
            while (v % p[j] == 0 && count < c[j]) {    
                v /= p[j];
                count++;
            }
            used += count;
            factor_sum += p[j] * count;
        }
        if (v == 1 && factor_sum == i && 1 <= used && used < amount) {
            cout << sum - i << '\n';
            return;
        }
    }
}
/*
sum = 23
i = 8
v = 1
used = 2
factor_sum = 8
*/
int main() {
    int T;
    cin >> T;
    while (T--) {
        solve();
    }
    return 0;
}