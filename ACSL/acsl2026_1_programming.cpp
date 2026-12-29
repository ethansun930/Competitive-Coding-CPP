#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);


vector<int> gen_seq(char kind, int n, int terms, int start) {
    vector<int> ans(terms);
    if (kind == 'A') {
        ans[0] = start;
        for (int i = 1; i < terms; i++) {
            ans[i] = ans[i - 1] + n;
        }
    }
    else if (kind == 'G') {
        ans[0] = start;
        for (int i = 1; i < terms; i++) {
            if (n > 1) {
                ans[i] = ans[i - 1] * n;
            }
            else {
                ans[i] = ans[i - 1]/n;
            }
        }
    }
    else if (kind == 'F') {
        ans[0] = start;
        if (terms > 1) {
            ans[1] = ans[0] + n;
            for (int i = 2; i < terms; i++) {
                ans[i] = ans[i - 1] + ans[i - 2];
            }
        }
    }
    else if (kind == 'T') {
        ans[0] = start;
        int new_n = n;
        for (int i = 1; i < terms; i++) {
            ans[i] = ans[i - 1] + new_n;
            if (new_n > 1) {
                new_n++;
            }
            else {
                new_n--;
            }
        }
    }
    else {
        ans[0] = start;
        for (int i = 1; i < terms; i++) {
            if (ans[i - 1]%2 == 0) {
                ans[i] = ans[i - 1]/2;
            }
            else {
                ans[i] = ans[i - 1] * 3 + n;
            }
        }
    }
    return ans;
}
bool is_prime(int n) {
    if (n == 1) {
        return false;
    }
    for (int i = 3; i <= sqrt(n); i += 2) {
        if (n%i == 0) {
            return false;
        }
    }
    return true;
}
string compareSums(string kinds, int n, int terms, int start) {
    int kind_size = kinds.length();
    int best = 0;
    char at = ' ';
    for (int i = 0; i < kind_size; i++) {
        int sum = 0;
        vector<int> sequence = gen_seq(kinds[i], n, terms, start);
        for (int j = 0; j < terms; j++) {
            if (sequence[j]%2 == 0) {
                sum += sequence[j];
            }
            else if (is_prime(sequence[j])) {
                sum += sequence[j];
            }
        }
        if (sum > best) {
            best = sum;
            at = kinds[i];
        }
    }
    string ans = "";
    ans += at;
    ans += ' ';
    ans += to_string(best);
    return ans;
}    

int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string kinds;
    getline(cin, kinds);

    string n_temp;
    getline(cin, n_temp);

    int n = stoi(ltrim(rtrim(n_temp)));

    string terms_temp;
    getline(cin, terms_temp);

    int terms = stoi(ltrim(rtrim(terms_temp)));

    string start_temp;
    getline(cin, start_temp);

    int start = stoi(ltrim(rtrim(start_temp)));

    string result = compareSums(kinds, n, terms, start);

    fout << result << "\n";

    fout.close();

    return 0;
}

string ltrim(const string &str) {
    string s(str);

    s.erase(
        s.begin(),
        find_if(s.begin(), s.end(), not1(ptr_fun<int, int>(isspace)))
    );

    return s;
}

string rtrim(const string &str) {
    string s(str);

    s.erase(
        find_if(s.rbegin(), s.rend(), not1(ptr_fun<int, int>(isspace))).base(),
        s.end()
    );

    return s;
}
