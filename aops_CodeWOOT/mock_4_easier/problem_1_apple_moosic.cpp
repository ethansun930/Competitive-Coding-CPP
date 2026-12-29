#include<iostream>
#include<vector>
#include<utility>
#include<algorithm>
using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int N;
    cin >> N;
    vector<int> S(3 * N);
    for (int i = 0; i < N; i++) {
        cin >> S[i];
        S[i + N] = S[i];
        S[i + 2 * N] = S[i];
    }
    vector<int> next_greater(3 * N, 3 * N);
    vector<int> s;
    for (int i = 3 * N - 1; i >= 0; i--) {
        while (!s.empty() && S[s.back()] <= S[i]) {
            s.pop_back();
        }
        if (!s.empty()) {
            next_greater[i] = s.back();
        }
        s.push_back(i);
    }
    vector<int> next_less_half(3 * N, 3 * N);
    s.clear();
    for (int i = 3 * N - 1; i >= 0; i--) {
        if (!s.empty() && 2 * S[s[0]] < S[i]) {
            int left = 0;
            int right = s.size();
            while (left < right) {
                int mid = (left + right)/2;
                if (2 * S[s[mid]] < S[i]) {
                    left = mid + 1;
                }
                else {
                    right = mid;
                }
            }
            next_less_half[i] = s[left - 1];
        }
        while (!s.empty() && S[s.back()] >= S[i]) {
            s.pop_back();
        }
        s.push_back(i);
    }
    vector<pair<int, int>> vals(3 * N);
    for (int i = 0; i < 3 * N; i++) {
        vals[i].first = S[i];
        vals[i].second = i;
    }
    sort(vals.begin(), vals.end());
    vector<int> ans(3 * N, 3 * N);
    for (int i = 3 * N - 1; i >= 0; i--) {
        int idx = vals[i].second;
        if (next_greater[idx] > next_less_half[idx]) {
            ans[idx] = next_less_half[idx];
        }
        else if (next_greater[idx] < 3 * N) {
            ans[idx] = ans[next_greater[idx]];
        }
    }
    for (int i = 0; i < N - 1; i++) {
        cout << ans[i] - i << ' ';
    }
    cout << ans[N - 1] - N + 1 << '\n';
    return 0;
}