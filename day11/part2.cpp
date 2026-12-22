#include <iostream>
#include <string>
#include <unordered_map>
#include <vector>

int32_t main() {
    freopen("input.txt", "r", stdin);

    std::unordered_map<std::string, std::vector<std::string>> graph;
    std::unordered_map<std::string, int> incoming;

    std::string node;
    std::string active;

    while (std::cin >> node) {
        if (*node.rbegin() == ':') {
            active = node;
            active.pop_back();
        } else {
            graph[active].push_back(node);
            incoming[node]++;
        }
    }

    std::vector<std::string> topo_sort;

    for (auto& [x, y] : graph) {
        if (incoming[x] == 0) {
            topo_sort.push_back(x);
        }
    }

    auto it = topo_sort.begin();

    for (std::size_t i = 0; i < topo_sort.size(); ++i) {
        const std::string cur = topo_sort[i];

        for (const std::string& next : graph[cur]) {
            incoming[next]--;
            if (incoming[next] == 0) {
                topo_sort.push_back(next);
            }
        }
    }

    // for(auto x: topo_sort) std::cout << x << ' ';
    // std::cout << '\n';

    std::vector<std::unordered_map<std::string, int>> num_ways(3);

    std::string first = "dac";
    std::string second = "fft";

    for (std::string s : topo_sort) {
        if (s == first) {
            break;
        } else if (s == second) {
            swap(first, second);
            break;
        }
    }

    num_ways[0]["svr"] = 1;
    num_ways[1][first] = 1;
    num_ways[2][second] = 1;

    for (int _ = 0; _ < 3; _++) {
        for (std::string& cur : topo_sort) {
            for (std::string& next : graph[cur]) {
                num_ways[_][next] += num_ways[_][cur];
            }
        }
    }

    std::cout << 1LL * num_ways[0][first] * num_ways[1][second] * num_ways[2]["out"] << '\n';
}

