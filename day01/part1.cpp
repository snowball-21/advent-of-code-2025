#include <bits/stdc++.h>

using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    freopen("input.txt", "r", stdin);

    int cur = 50;
    int ans = 0;
    string str;
    while (cin >> str) {
        cur += 100;

        int dir = 2 * (str[0] == 'R') - 1;

        str = str.substr(1, str.length() - 1);

        int num = stoi(str);
        num %= 100;

        cur += dir * num;

        cur %= 100;

        if (cur == 0) ans++;
    }

    cout << ans << endl;
}