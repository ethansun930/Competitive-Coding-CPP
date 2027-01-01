#include<iostream>
#include<vector>
#include<cmath>
using namespace std;

struct Fenwick_Tree {
    vector<long long> tree;
    long long size;
    Fenwick_Tree(long long N) {
        size = N + 1;
        while ((size & (size - 1)) != 0) {
            size += size & -size;
        }
        for (long long i = 0; i < size; i++) {
            tree.push_back(0);
        }
    }
    void add(long long idx) {
        long long i = idx + 1;
        while (i < size) {
            tree[i]++;
            i += i & -i;
        }
    }
    long long sum(long long l, long long r) {
        long long ans = 0;
        long long left = l;
        while (left > 0) {
            ans -= tree[left];
            left -= left & -left;
        }
        long long right = r + 1;
        while (right > 0) {
            ans += tree[right];
            right -= right & -right;
        }
        return ans;
    }
};
void solve() {
    long long N;
    cin >> N;
    vector<long long> match(N, 0);
    long long greater = 0;
    long long less = 0;
    vector<long long> p(N);
    for (long long i = 0; i < N; i++) {
        cin >> p[i];
        p[i]--;
        if (p[i] >= i) {
            greater++;
        }
        else {
            less++;
        }
        match[(p[i] - i + N)%N]++;
    }
    Fenwick_Tree tree = Fenwick_Tree(N);
    long long inversions = 0;
    for (long long i = N - 1; i >= 0; i--) {
        inversions += tree.sum(0, p[i]);
        tree.add(p[i]);
    }
    long long val = 0;
    for (long long i = 0; i < N; i++) {
        val += abs(p[i] - i);
    }
    int amount = 0;
    vector<int> works;
    for (int i = 0; i < N; i++) {
        if (inversions <= val/2) {
            amount++;
            works.push_back(i);
        }
        int s = (N - i - 1)%N;
        inversions += 2 * p[s] - N + 1;
        greater -= match[i] - 1;
        less += match[i] - 1;
        val += less;
        val -= greater - 1;
        val -= abs(p[s] - N + 1);
        val += abs(p[s]);
    }
    cout << amount << '\n';
    for (int i = 0; i < amount - 1; i++) {
        cout << works[i] << ' ';
    }
    if (amount != 0) {
        cout << works[amount - 1] << '\n';
    }
    else {
        cout << '\n';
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