#include<iostream>
#include<vector>
#include<string>
using namespace std;

struct Fenwick_Tree {
    vector<int> Tree;
    vector<int> val;
    int size;
    Fenwick_Tree(int N) {
        size = N + 1;
        while ((size & (size - 1)) != 0) {
            size += size & -size;
        }
        for (int i = 0; i <= size; i++) {
            Tree.push_back(0);
            val.push_back(0);
        }
    }
    void change(int idx) {
        int i = idx + 1;
        int chang = 1 - 2 * val[idx + 1];
        val[idx + 1] = 1 - val[idx + 1];
        while (i <= size) {
            Tree[i] += chang;
            i += i & -i;
        }
    }
    int sum(int l, int r) {
        int new_r = r + 1;
        int ans = 0;
        while (new_r > 0) {
            ans += Tree[new_r];
            new_r -= new_r & -new_r;
        }
        int new_l = l;
        while (new_l > 0) {
            ans -= Tree[new_l];
            new_l -= new_l & -new_l;
        }
        return ans;
    }
};
int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int N, Q;
    cin >> N >> Q;
    Fenwick_Tree tree = Fenwick_Tree(N - 1);
    string S;
    cin >> S;
    for (int i = 0; i < N - 1; i++) {
        if (S[i] != S[i + 1]) {
            tree.change(i);
        }
    }
    for (int q = 0; q < Q; q++) {
        char type;
        cin >> type;
        if (type == 'A') {
            int i;
            cin >> i;
            i--;
            if (i > 0) {
                tree.change(i - 1);
            }
            if (i < N - 1) {
                tree.change(i);
            }
        }
        else {
            int l, r;
            cin >> l >> r;
            l--;
            r--;
            cout << tree.sum(l, r - 1) << '\n';
        }
    }
    return 0;
}