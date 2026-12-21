#include <bits/stdc++.h>

using namespace std;

int main() {
    // ios_base::sync_with_stdio(false);
    // cin.tie(nullptr);
    // cout.tie(nullptr);

    freopen("input.txt", "r", stdin);

    vector<vector<string>> nums;
    vector<string> numbers;
    int ptr = 0;
    string str;
    while (getline(cin, str)) {
        nums.push_back({});
        stringstream ss(str);
        string x;

        while (ss >> x) nums[ptr].push_back(x);

        ptr++;
    }

    long long ans = 0;

    int n = nums.size();
    int m = nums[0].size();

    for (int i = 0; i < m; i++) {
        long long init = 0;

        if (nums[n - 1][i] == "*") init = 1;

        for (int j = 0; j < n - 1; j++) {
            if (nums[n - 1][i] == "*")
                init *= stoll(nums[j][i]);
            else
                init += stoll(nums[j][i]);
        }

        ans += init;
    }

    cout << ans << endl;
}