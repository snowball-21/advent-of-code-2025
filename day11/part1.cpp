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

    std::unordered_map<std::string, int> num_ways;
    num_ways["you"] = 1;

    for (std::string& cur : topo_sort) {
        for (std::string& next : graph[cur]) {
            num_ways[next] += num_ways[cur];
        }
    }

    std::cout << num_ways["out"] << '\n';
}