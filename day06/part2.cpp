#include <bits/stdc++.h>

using namespace std;

int main() {
    // ios_base::sync_with_stdio(false);
    // cin.tie(nullptr);
    // cout.tie(nullptr);

    freopen("input.txt", "r", stdin);

    vector<string> numbers;

    string str;
    while (getline(cin, str)) {
        str += ' ';
        numbers.push_back(str);
    }

    vector<string> group;
    long long ans = 0;

    for (int i = 0; i < numbers[0].size(); i++) {
        string curnum;
        char op;
        for (int j = 0; j < numbers.size(); j++) {
            if (numbers[j][i] == '+' || numbers[j][i] == '*') {
                op = numbers[j][i];
            } else if (numbers[j][i] == ' ') {
                continue;
            }

            else
                curnum += numbers[j][i];
        }

        if (curnum == "") {
            long long init;
            if (op == '+') {
                init = 0;
                for (string x : group) init += stoll(x);
            }

            else {
                init = 1;
                for (string x : group) init *= stoll(x);
            }

            ans += init;

            curnum = "";
            group.clear();
        }

        else {
            group.push_back(curnum);
            curnum = "";
        }
    }

    cout << ans << endl;
}