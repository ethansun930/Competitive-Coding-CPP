#include<iostream>
#include<algorithm>
#include<vector>
#include<set>
using namespace std;

long long curr_x;
struct Seg {
    long long x1, y1, x2, y2;
    int id;
}
long double eval_y(const Seg& s) {
    return 
}
void solve() {
    int N;
    cin >> N;
    vector<Line> lines(N);
    for (int i = 0; i < N; i++) {
        cin >> lines[i].a.x >> lines[i].a.y; >> lines[i].b.x >> lines[i].b.y;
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
/*
s:
x1, y1
x2, y2
y = (y1 - y2)/(x1 - x2)x + y1 - (y1 - y2)/(x1 - x2)x1
*/