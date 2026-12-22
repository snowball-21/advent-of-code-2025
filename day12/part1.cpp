#include <iostream>
#include <vector>

int32_t main() {
    freopen("input.txt", "r", stdin);

    std::string number;

    std::vector<int> help;

    int skip = 30;
    while(skip--) {
        getline(std::cin, number);
        if(*number.rbegin() == ':') {
            help.push_back(0);
        } else {
            for(char c: number) {
                *help.rbegin() += (c == '#');
            }
        }
    }

    int ans = 0;
    int ptr = 0;
    int area = 0;
    while (std::cin >> number) {
        if(*number.rbegin() == ':') {
            ans += (area > 0);
            ptr = 0;
            int pos = number.find('x');
            area = stoi(number.substr(0, pos)) * stoi(number.substr(pos + 1));
        } else {
            area -= stoi(number) * help[ptr++];
        }
    }

    ans += (area > 0);

    std::cout << ans << '\n';
}

// This solution works on hopes and dreams. There are so many configs I am hoping one of them fits.