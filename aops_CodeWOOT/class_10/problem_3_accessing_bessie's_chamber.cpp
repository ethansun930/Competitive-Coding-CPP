#include<iostream>
#include<utility>
using namespace std;

long long mod_pow(long long a, long long b, long long mod) {
    if (b == 0) {
        return 1;
    }
    long long recur = mod_pow(a, b/2, c);
    if (b%2 == 0) {
        return (recur * recur)%C;
    }
    else {
        return ((recur * recur)%C * a)%C;
    }
}
int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    long long A, B, C;
    cin >> A >> B >> C;
    A %= C;
    B %= C;
    A = mod_pow(A, B, C);
    pair<long long, long long> equ1 = {C, 1};
    pair<long long, long long> equ2 = {A, 1};
    while (equ2.first != 1) {
        long long mul = equ1.first/equ2.first;
        equ1.first -= (equ2.first * mul)%C;
        equ1.first = (equ1.first%C + C)%C
        equ1.second -= (equ2.second * mul)%C;
        equ1.second = (equ1.second%C + C)%C;
    }
    cout << equ2.second << '\n';
    return 0;
}