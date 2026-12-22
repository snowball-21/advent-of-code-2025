#include <bits/stdc++.h>
#define int long long
using namespace std;

#define vprint(arr)       \
    cout << #arr << ": "; \
    for (auto x : arr) {  \
        cout << x << ' '; \
    }                     \
    cout << endl;
#define v2print(arr)              \
    cout << #arr << ": " << endl; \
    for (auto x : arr) {          \
        cout << x << endl;        \
    }
template <class A, class B>
ostream& operator<<(ostream& os, const pair<A, B>& p) {
    return os << '(' << p.first << " " << p.second << ')';
}

int32_t main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);

    freopen("input.txt", "r", stdin);

    string str;
    vector<pair<int, int>> arr;

    while (getline(cin, str)) {
        pair<int, int> cur;
        cur.first = stoll(str.substr(0, str.find(',')));
        str = str.substr(str.find(',') + 1);
        cur.second = stoll(str);

        arr.push_back(cur);
    }

    // sort(arr.begin(),arr.end());

    int ans = 0;

    for (int i = 0; i < arr.size(); i++) {
        for (int j = i + 1; j < arr.size(); j++) {
            ans = max(abs((arr[i].first - arr[j].first + 1) * (arr[i].second - arr[j].second + 1)), ans);
        }
    }

    cout << ans << endl;
}
