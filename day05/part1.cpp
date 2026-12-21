#include <algorithm>
#include <cstdint>
#include <iostream>
#include <string>
#include <vector>

int32_t main() {
    freopen("input.txt", "r", stdin);

    std::string str;

    std::vector<std::pair<long long, long long>> ranges;

    while ((std::getline(std::cin, str)) && !str.empty()) {
        int x = str.find('-');
        ranges.push_back({stoll(str.substr(0, x)), stoll(str.substr(x + 1))});
    }

    std::sort(ranges.begin(), ranges.end());
    ranges.push_back({INT64_MAX, INT64_MAX});

    std::vector<long long> to_check;
    long long x;
    while (std::cin >> x) {
        to_check.push_back(x);
    }

    std::cerr << "Ranges:\n";
    for (const auto& range : ranges) {
        std::cerr << range.first << "-" << range.second << "\n";
    }

    std::cerr << "Values:\n";
    for (long long x : to_check) {
        std::cerr << x << "\n";
    }

    std::sort(to_check.begin(), to_check.end());

    int ptr = 0;
    int ans = 0;
    long long last = 0;
    long long begin = 0;
    for (long long& x : to_check) {
        while (x > last) {
            last = ranges[ptr].second;
            begin = ranges[ptr].first;
            ptr++;
        }

        if (x >= begin) {
            ans++;
        }
    }

    std::cout << ans;
}