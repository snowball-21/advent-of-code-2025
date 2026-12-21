#include <cmath>
#include <iostream>
#include <string>
#include <vector>

int32_t main() {
    freopen("input.txt", "r", stdin);
    std::string all_ranges;
    std::cin >> all_ranges;
    all_ranges.push_back(',');

    std::string cur_range;
    std::vector<std::string> numbers;
    std::string cur_number = "";

    for (char& c : all_ranges) {
        if (!(c >= '0' && c <= '9')) {
            numbers.push_back(cur_number);
            cur_number.clear();
        } else {
            cur_number += c;
        }
    }

    long long ans = 0;

    for (int i = 0; i < numbers.size(); i += 2) {
        int begin, end;
        int half_cur_len_begin = numbers[i].length() / 2;
        if (numbers[i].length() % 2) {
            begin = int(pow(10, half_cur_len_begin));
        } else {
            begin = std::stoll(numbers[i].substr(0, half_cur_len_begin));
            if (begin < std::stoll(numbers[i].substr(half_cur_len_begin, half_cur_len_begin))) {
                begin++;
            }
        }

        int half_cur_len_end = numbers[i + 1].length() / 2;
        if (numbers[i + 1].length() % 2) {
            end = int(pow(10, half_cur_len_end)) - 1;
        } else {
            end = std::stoll(numbers[i + 1].substr(0, half_cur_len_end));
            if (end > std::stoll(numbers[i + 1].substr(half_cur_len_end, half_cur_len_end))) {
                end--;
            }
        }

        // std::cout << "[" << numbers[i] << " -> " << numbers[i + 1] << "]\n";
        // std::cout << "[" << begin << " -> " << end << "]\n";
        if (begin > end) {
            // std::cout << "range skipped \n";
            continue;
        }

        // std::cout << "num digits: ";

        for (int i = std::to_string(begin).length(); i <= std::to_string(end).length(); i++) {
            // std::cout << i << " ";
            int first = pow(10, i - 1);
            int last = 10 * first - 1;
            if (i == std::to_string(begin).length()) first = begin;
            if (i == std::to_string(end).length()) last = end;

            ans += 1LL * ((pow(10, i) + 1) * ((first + last) * (last - first + 1))) / 2;
        }

        // std::cout << '\n'
        //           << ans << '\n';
    }

    std::cout << ans;
}