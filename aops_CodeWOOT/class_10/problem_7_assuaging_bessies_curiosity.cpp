#include<iostream>
#include<vector>
#include<utility>
#include<map>
#include<algorithm>
using namespace std;

long long N;
long long memo[64001][2] = {{0}};
long long solve(long long a, long long b) {
    if (a >= b) {
        return 0;
    }
    if (b == 1) {
        return 1;
    }
    if (b - a == 1) {
        return 0;
    }
    long long id = 32000 + N/b;
    if (b <= 32000) {
        id = b;
    }
    if (memo[id][a%2] != 0) {
        return memo[id][a%2];
    }
    long long ans = ((b - a) * (b - a + 1))/2;
    for (long long i = 2; i <= b;) {
        long long j = b/(b/i);
        if (a/i != 0) {
            j = min(j, a/(a/i));
        }
        ans -= (j - i + 1) * solve(a/i, b/i);
        i = j + 1;
    }
    memo[id][a%2] = ans;
    return ans;
}
int main() {
    int A, B, C;
    cin >> A >> B >> C;
    N = B/C;
    cout << solve((A - 1)/C, B/C) << '\n';
    return 0;
}