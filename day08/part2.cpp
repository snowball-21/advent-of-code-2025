#include <bits/stdc++.h>
#define int long long
using namespace std;
using T = pair<long long, pair<int, int>>;

int find_parent(int cur, vector<int>& parent) {
    if (parent[cur] != cur) {
        parent[cur] = find_parent(parent[cur], parent);
    }

    return parent[cur];
}

void unionfind(int x, int y, vector<int>& parent, vector<int>& size, int& groups) {
    x = find_parent(x, parent);
    y = find_parent(y, parent);

    if (x == y) return;

    if (size[x] > size[y]) {
        size[x] += size[y];
        parent[y] = x;
    } else {
        size[y] += size[x];
        parent[x] = y;
    }
    groups--;

    return;
}

pair<int, int> get_size(int u, vector<int>& parent, vector<int>& size) {
    u = find_parent(u, parent);
    return {size[u], u};
}

int32_t main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    freopen("input.txt", "r", stdin);
    string str;
    priority_queue<T, vector<T>, greater<T>> distances;
    vector<tuple<int, int, int>> boxes;
    while (getline(cin, str)) {
        tuple<int, int, int> cur;
        int first = str.find(',');
        get<0>(cur) = stoi(str.substr(0, first));
        str = str.substr(first + 1);
        first = str.find(',');
        get<1>(cur) = stoi(str.substr(0, first));
        str = str.substr(first + 1);
        get<2>(cur) = stoi(str);
        boxes.push_back(cur);
    }

    for (int i = 0; i < boxes.size(); i++) {
        for (int j = i + 1; j < boxes.size(); j++) {
            long long dist = (get<0>(boxes[i]) - get<0>(boxes[j])) * (get<0>(boxes[i]) - get<0>(boxes[j])) +
                             (get<1>(boxes[i]) - get<1>(boxes[j])) * (get<1>(boxes[i]) - get<1>(boxes[j])) +
                             (get<2>(boxes[i]) - get<2>(boxes[j])) * (get<2>(boxes[i]) - get<2>(boxes[j]));

            distances.push({dist, {i, j}});
            // distances.pop();
        }
    }
    vector<int> parent(boxes.size());
    vector<int> size(boxes.size(), 1);
    int groups = boxes.size();

    for (int i = 0; i < boxes.size(); i++) parent[i] = i;
    while (!distances.empty()) {
        auto [u, v] = (distances.top()).second;
        distances.pop();

        unionfind(u, v, parent, size, groups);

        if (groups == 1) {
            cout << get<0>(boxes[u]) * get<0>(boxes[v]) << endl;
            return 0;
        }
    }
}
