#include <bits/stdc++.h>

using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);

    freopen("input.txt", "r", stdin);

    string bank;

    int ans = 0;

    while (cin >> bank) {
        int n = bank.length();
        int d1 = bank[0] - '0';
        int d2 = bank[n - 1] - '0';

        for (int i = 1; i < n - 1; i++) {
            if (bank[i] - '0' > d1) {
                d1 = bank[i] - '0';
                d2 = bank[n - 1] - '0';
            }

            else if (bank[i] - '0' > d2) {
                d2 = bank[i] - '0';
            }
        }

        ans += 10 * d1 + d2;
    }

    cout << ans << endl;
}