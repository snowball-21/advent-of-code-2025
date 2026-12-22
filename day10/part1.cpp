#include <iostream>
#include <string>
#include <vector>

int recur(int num, int index, std::vector<int>& buttons, std::vector<std::vector<int>>& dp) {
    if (index == buttons.size()) {
        if (num == 0)
            return 0;
        else
            return buttons.size() + 1;
    } else if (dp[num][index] != -1) {
        return dp[num][index];
    } else {
        return dp[num][index] = std::min(1 + recur(num ^ buttons[index], index + 1, buttons, dp),
                                         recur(num, index + 1, buttons, dp));
    }
}

int32_t main() {
    std::freopen("input.txt", "r", stdin);

    std::string str;

    int ans = 0;

    while (getline(std::cin, str)) {
        int target_number = 0;
        int num_bits = 0;
        int i;
        for (i = 1; i < str.length(); i++) {
            if (str[i] == ']') {
                break;
            } else if (str[i] == '#') {
                target_number += (1 << (i - 1));
            }
            num_bits++;
        }

        std::vector<int> buttons;
        bool started = false;
        std::string cur_button = "";

        for (i += 1; i < str.length(); i++) {
            if (str[i] == '(') {
                started = true;
                buttons.push_back(0);
            } else if (started) {
                if (str[i] >= '0' && str[i] <= '9') {
                    buttons[buttons.size() - 1] += (1 << (str[i] - '0'));
                } else if (str[i] == ')') {
                    started = false;
                }
            }
        }

        // std::cout << target_number << '\n';

        std::vector<std::vector<int>> dp(1 << num_bits, std::vector<int>(buttons.size(), -1));
        ans += recur(target_number, 0, buttons, dp);

        // for (int x : buttons) std::cout << x << " ";

        // std::cout << '\n';
    }

    std::cout << ans << '\n';
}
