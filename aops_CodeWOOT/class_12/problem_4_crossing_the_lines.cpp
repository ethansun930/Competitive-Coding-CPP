#include<iostream>
#include<vector>
using namespace std;

struct Fenwick_Tree {
    vector<int> tree;
    int size;
    Fenwick_Tree(int N) {
        size = N + 1;
        while ((size & (size - 1)) != 0) {
            size += size & -size;
        }
        for (int i = 0; i < N; i++) {
            tree.push_back(0);
        }
    }
    void incre(int idx) {
        int i = idx;
        while (i <= size) {
            tree[i]++;
            i += i & -i;
        }
    }
    int sum(int idx) {
        int i = idx;
        int ans = 0;
        while (i > 0) {
            ans += tree[i];
            i -= i & -i;
        }
        return ans;
    }
};
int main() {
    int N;
    cin >> N;
    vector<int> p(N);
    for (int i = 0; i < N; i++) {
        cin >> p[i];
    }
    long long ans = 0;
    Fenwick_Tree tree = Fenwick_Tree(N);
    for (int i = N - 1; i >= 0; i--) {
        ans += tree.sum(p[i]);
        tree.incre(p[i]);
    }
    cout << ans << '\n';
    return 0;
}