#include<iostream>
#include<vector>
#include<set>
#include<utility>
#include<algorithm>
using namespace std;

struct Fenwick_Tree {
    vector<int> tree;
    int size;
    Fenwick_Tree(int N) {
        size = N + 1;
        while ((size & (size - 1)) != 0) {
            size += size & -size;
        }
        for (int i = 0; i <= size; i++) {
            tree.push_back(0);
        }
    }
    void add(int idx, int val) {
        int i = idx + 1;
        while (i <= size) {
            tree[i] += val;
            i += i & -i;
        }
    }
    int sum(int l, int r) {
        int ans = 0;
        int right = r + 1;
        while (right > 0) {
            ans += tree[right];
            right -= right & -right;
        }
        int left = l;
        while (left > 0) {
            ans -= tree[left];
            left -= left & -left;
        }
        return ans;
    }
};
struct DSU {
    vector<int> parent;
    vector<int> sizes;
    int components;
    int N;
    DSU(int size) {
        N = size;
        components = N;
        for (int i = 0; i < N; i++) {
            parent.push_back(i);
            sizes.push_back(1);
        }
    }
    int find(int i) {
        if (i == parent[i]) {
            return i;
        }
        parent[i] = find(parent[i]);
        return parent[i];
    }
    void merge(int i, int j) {
        int rooti = find(i);
        int rootj = find(j);
        if (rooti == rootj) {
            return;
        }
        if (sizes[rooti] < sizes[rootj]) {
            parent[rooti] = rootj;
            sizes[rootj] += sizes[rooti];
        }
        else {
            parent[rootj] = rooti;
            sizes[rooti] += sizes[rootj];
        }
        components--;
    }
};
struct Event {
    int type, y, x1, x2, id;
    bool operator<(const Event& other) const {
        if (y == other.y) {
            return type < other.type;
        }
        return y < other.y;
    }
};
void solve() {
    int N;
    cin >> N;
    vector<Event> events;
    vector<int> x;
    for (int i = 0; i < N; i++) {
        int x1, y1, x2, y2;
        cin >> x1 >> y1 >> x2 >> y2;
        if (x1 > x2) {
            swap(x1, x2);
        }
        if (y1 > y2) {
            swap(y1, y2);
        }
        x.push_back(x1);
        x.push_back(x2);
        if (x1 == x2) {
            events.push_back({0, y1, x1, x1, i});
            events.push_back({2, y2, x1, x1, i});
        }
        else {
            events.push_back({1, y1, x1, x2, i});
        }
    }
    sort(x.begin(), x.end());
    x.erase(unique(x.begin(), x.end()), x.end());
    for (Event& event : events) {
        event.x1 = (int)(lower_bound(x.begin(), x.end(), event.x1) - x.begin());
        event.x2 = (int)(lower_bound(x.begin(), x.end(), event.x2) - x.begin());
    }
    sort(events.begin(), events.end());
    int xs = x.size();
    Fenwick_Tree tree = Fenwick_Tree(xs);
    DSU dsu = DSU(N);
    set<pair<int, int>> active;
    set<int> unmerged;
    long long intersections = 0;
    for (Event event : events) {
        if (event.type == 0) {
            tree.add(event.x1, 1);
            auto it = active.insert({event.x1, event.id}).first;
            if (it != active.begin()) {
                unmerged.insert(prev(it)->first);
            }
            if (next(it) != active.end()) {
                unmerged.insert(it->first);
            }
        }
        else if (event.type == 2) {
            tree.add(event.x1, -1);
            auto it = active.find({event.x1, event.id});
            if (it == active.begin()) {
                active.erase({event.x1, event.id});
                unmerged.erase(event.x1);
            }
            else {
                if (next(it) != active.end() && (unmerged.find(event.x1) != unmerged.end() || unmerged.find(prev(it)->first) != unmerged.end())) {
                    unmerged.insert(prev(it)->first);
                }
                if (next(it) == active.end()) {
                    unmerged.erase(prev(it)->first);
                }
                unmerged.erase(event.x1);
                active.erase({event.x1, event.id});
            }
        }
        else {
            intersections += (long long)tree.sum(event.x1, event.x2);
            auto it = active.lower_bound({event.x1, -1});
            if (it != active.end() && it->first <= event.x2) {
                dsu.merge(event.id, it->second);
                auto u_it = unmerged.lower_bound(it->first);
                while (u_it != unmerged.end() && *u_it < event.x2) {
                    auto a_it = active.lower_bound({*u_it, -1});
                    if (next(a_it) != active.end() && next(a_it)->first <= event.x2) {
                        dsu.merge(a_it->second, next(a_it)->second);
                        u_it = unmerged.erase(u_it);
                    }
                    else {
                        break;
                    }
                }
            }
        }
    }
    cout << intersections - N + dsu.components << '\n';
}
int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int T;
    cin >> T;
    while (T--) {
        solve();
    }
    return 0;
}