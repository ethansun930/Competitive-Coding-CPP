#include<iostream>
#include<vector>
#include<string>
#include<cmath>
#include<climits>
#include<alogrithm>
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
    int l = len_w - 1 + ceil(N/p)
    if (X == 1) {
        cout <<  l << '\n';
        return;
    }
    vector<vector<int>> next_s(len_w + 1, vector<int>(26));
    for (int i = 0; i <= len_w; i++) {
        for (int j = 0; j < 26; j++) {
            curr = W.substr(0, i) + (j + 'A');
            for (int k = min(len_w, i + 1); k >= 0; k--) {
                if (curr.substr(i + 1 - k) == W.substr(0, k)) {
                    next_s[i][j] = k;
                }
            }
        }
    }
    
}
int main() {
    int T;
    cin >> T;
    while (T--) {
        solve();
    }
    return 0;
}