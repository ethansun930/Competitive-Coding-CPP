#include<iostream>
#include<map>
#include<string>
using namespace std;

struct Comp {
    bool operator() (const pair<int, int>& a, const pair<int, int>& b) const {
        return (long long)a.first * b.second < (long long)a.second * b.first;
    }
};
int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int N;
    cin >> N;
    string S;
    cin >> S;
    map<pair<int, int>, int, Comp> past;
    int a = 0;
    int b = 0;
    for (int i = 0; i < N; i++) {
        if (S[i] == 'a') {
            a++;
        }
        else {
            b++;
        }
        past[{a, b}]++;
        cout << past[{a, b}];
        if (i == N - 1) {
            cout << '\n';
        }
        else {
            cout << ' ';
        }
    }
    return 0;
}