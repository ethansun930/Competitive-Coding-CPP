#include<iostream>
#include<cmath>
using namespace std;

bool is_sq[5000001];
bool two_sq[5000001];
void solve() {
    int N;
    cin >> N;
    if (is_sq[N]) {
        cout << N << '\n';
        return;
    }
    if (two_sq[N]) {
        for (int i = 1; i * i < N; i++) {
            if (is_sq[N - i * i]) {
                cout << i * i << ' ' << N - i * i << '\n';
                return;
            }
        }
    }
    for (int i = 1; i * i < N; i++) {
        if (two_sq[N - i * i]) {
            for (int j = i; j * j < N - i * i; j++) {
                if (is_sq[N - i * i - j * j]) {
                    cout << i * i << ' ' << j * j << ' ' << N - i * i - j * j << '\n';
                    return;
                }
            }
        }
    }
    for (int i = 1; i * i < N; i++) {
        for (int j = i; j * j < N - i * i; j++) {
            if (two_sq[N - i * i - j * j]) {
                for (int k = j; k * k < N - i * i - j * j; k++) {
                    if (is_sq[N - i * i - j * j - k * k]) {
                        cout << i * i << ' ' << j * j << ' ' << k * k << ' ' << N - i * i - j * j - k * k << '\n';
                        return;
                    }
                }
            }
        }
    }
}
int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    for (int i = 1; i * i <= 5000000; i++) {
        is_sq[i * i] = true;
    }
    for (int i = 1; i * i <= 5000000; i++) {
        for (int j = i; j * j <= 5000000 - i * i; j++) {
            two_sq[i * i + j * j] = true;
        }
    }
    int T;
    cin >> T;
    while (T--) {
        solve();
    }
    return 0;
}