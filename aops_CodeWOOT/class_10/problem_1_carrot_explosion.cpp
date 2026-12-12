#include<iostream>
using namespace std;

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
int main() {
    long long C, W, A, M;
    cin >> C >> W >> A >> M;
    if (M == 1) {
        cout << (C + (W * A)%1000000007)%1000000007 << '\n';
    }
    else {
        if (C + A > C * M) {
            cout << ((C + A)%1000000007 * mod_pow(M, W - 1))%1000000007 << '\n';
        }
        else {
            cout << (C * mod_pow(M, W))%1000000007 << '\n';
        }
    }
    return 0;
}