#include <bits/stdc++.h>
#define int long long
using namespace std;

int find_parent(int cur, vector<int>& parent) {
    if (parent[cur] != cur) {
        parent[cur] = find_parent(parent[cur], parent);
    }

    return parent[cur];
}

void unionfind(int x, int y, vector<int>& parent, vector<int>& size) {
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
    priority_queue<pair<long long, pair<int, int>>> distances;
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

    int to_join = 1000;
    while (to_join--) {
        distances.push({INT64_MAX, {-1, -1}});
    }
    for (int i = 0; i < boxes.size(); i++) {
        for (int j = i + 1; j < boxes.size(); j++) {
            long long dist = (get<0>(boxes[i]) - get<0>(boxes[j])) * (get<0>(boxes[i]) - get<0>(boxes[j])) +
                             (get<1>(boxes[i]) - get<1>(boxes[j])) * (get<1>(boxes[i]) - get<1>(boxes[j])) +
                             (get<2>(boxes[i]) - get<2>(boxes[j])) * (get<2>(boxes[i]) - get<2>(boxes[j]));

            distances.push({dist, {i, j}});
            distances.pop();
        }
    }
    vector<int> parent(boxes.size());
    vector<int> size(boxes.size(), 1);
    for (int i = 0; i < boxes.size(); i++) parent[i] = i;
    while (!distances.empty()) {
        auto [u, v] = (distances.top()).second;
        distances.pop();

        unionfind(u, v, parent, size);
    }
    pair<int, int> max1 = {1, -1}, max2 = {-1, -1}, max3 = {-1, -1};
    for (int i = 0; i < boxes.size(); i++) {
        auto [x, y] = get_size(i, parent, size);
        if (y == max1.second || y == max2.second || y == max3.second) continue;

        if (x > max1.first) {
            max3 = max2;
            max2 = max1;
            max1 = {x, y};
        }

        else if (x > max2.first) {
            max3 = max2;
            max2 = {x, y};
        }

        else if (x > max3.first) {
            max3 = {x, y};
        }
    }

    cout << max1.first * max2.first * max3.first << endl;
}
