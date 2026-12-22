#include <bits/stdc++.h>
using namespace std;

int dx[] = {0, 0, 1, -1};
int dy[] = {1, -1, 0, 0};

int32_t main() {
    freopen("input.txt", "r", stdin);
    // freopen("output.txt", "w", stdout);

    string str;
    vector<pair<int, int>> coords;

    while (getline(cin, str)) {
        pair<int, int> cur;
        cur.first = stoll(str.substr(0, str.find(',')));
        str = str.substr(str.find(',') + 1);
        cur.second = stoll(str);

        coords.push_back(cur);
    }

    coords.push_back(coords[0]);

    map<int, int> compressed_x;
    vector<int> all_x;
    map<int, int> compressed_y;
    vector<int> all_y;

    for (int i = 0; i < coords.size() - 1; i++) {
        all_x.push_back(coords[i].first);
        all_y.push_back(coords[i].second);

        if (coords[i].first == coords[i + 1].first) {
            all_y.push_back((coords[i].second + coords[i + 1].second) / 2);
        } else {
            all_x.push_back((coords[i].first + coords[i + 1].first) / 2);
        }
    }

    sort(all_x.begin(), all_x.end());
    sort(all_y.begin(), all_y.end());

    compressed_x[all_x[0]] = 1;
    int x_index = 2;

    for (int i = 1; i < all_x.size(); i++) {
        if (all_x[i] != all_x[i - 1]) {
            compressed_x[all_x[i]] = x_index++;
        }
    }

    compressed_y[all_y[0]] = 1;
    int y_index = 2;

    for (int i = 1; i < all_y.size(); i++) {
        if (all_y[i] != all_y[i - 1]) {
            compressed_y[all_y[i]] = y_index++;
        }
    }
    x_index++;
    y_index++;

    vector<string> grid(x_index, string(y_index, '0'));

    for (auto& [x, y] : coords) {
        grid[compressed_x[x]][compressed_y[y]] = '#';
    }

    for (int i = 0; i < coords.size() - 1; i++) {
        auto [x1, y1] = coords[i];
        auto [x2, y2] = coords[i + 1];

        if (x1 == x2) {
            int start = min(compressed_y[y1], compressed_y[y2]);
            int end = max(compressed_y[y1], compressed_y[y2]);
            for (int y = start + 1; y < end; y++) {
                grid[compressed_x[x1]][y] = 'X';
            }
        } else {
            int start = min(compressed_x[x1], compressed_x[x2]);
            int end = max(compressed_x[x1], compressed_x[x2]);
            for (int x = start + 1; x < end; x++) {
                grid[x][compressed_y[y1]] = 'X';
            }
        }
    }

    // Now I can fill the exterior entirely using a graph traversal
    queue<pair<int, int>> q;
    q.push({0, 0});
    grid[0][0] = '.';

    while (!q.empty()) {
        auto [curx, cury] = q.front();
        q.pop();

        for (int dir = 0; dir < 4; dir++) {
            int nextx = curx + dx[dir];
            int nexty = cury + dy[dir];

            if (nextx >= 0 && nextx < x_index &&
                nexty >= 0 && nexty < y_index &&
                grid[nextx][nexty] == '0') {
                grid[nextx][nexty] = '.';
                q.push({nextx, nexty});
            }
        }
    }

    // for (auto s : grid) cout << s << endl;

    vector<vector<int>> pref_sum(x_index, vector<int>(y_index, 0));
    // FenwickTree ft(x_index, y_index);

    for (int i = 1; i < x_index; i++) {
        for (int j = 1; j < y_index; j++) {
            pref_sum[i][j] = pref_sum[i - 1][j] + pref_sum[i][j - 1] - pref_sum[i - 1][j - 1] + (grid[i][j] != '.');
        }
    }

    long long ans = 0;
    for (int i = 0; i < coords.size() - 1; i++) {
        for (int j = i + 1; j < coords.size() - 1; j++) {
            auto [x1, y1] = coords[i];
            auto [x2, y2] = coords[j];

            long long area = (abs(x1 - x2) + 1) * (abs(y1 - y2) + 1);

            x1 = compressed_x[x1];
            x2 = compressed_x[x2];
            y1 = compressed_y[y1];
            y2 = compressed_y[y2];

            if (x1 > x2) swap(x1, x2);
            if (y1 > y2) swap(y1, y2);

            x1--;
            y1--;

            int good_blocks = pref_sum[x2][y2] - pref_sum[x1][y2] - pref_sum[x2][y1] + pref_sum[x1][y1];

            if (good_blocks == (x2 - x1) * (y2 - y1)) {
                ans = max(ans, area);
            }
        }
    }

    cout << ans << '\n';
}
