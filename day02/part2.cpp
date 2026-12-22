#include <cmath>
#include <iostream>
#include <string>
#include <vector>

long long ans_given_repetitions(std::string start, std::string finish, int rep) {
    long long begin, end;
    long long ans = 0;
    int base_cur_len_begin = start.length() / rep;
    if (start.length() % rep) {
        begin = (long long)(pow(10, base_cur_len_begin));
    } else {
        begin = std::stoll(start.substr(0, base_cur_len_begin));
        for (int i = base_cur_len_begin; i < start.length(); i += base_cur_len_begin) {
            int group = std::stoll(start.substr(i, base_cur_len_begin));
            if (begin < group) {
                begin++;
                break;
            } else if (begin > group) {
                break;
            }
        }
    }

    int base_cur_len_end = finish.length() / rep;
    if (finish.length() % rep) {
        end = (long long)(pow(10, base_cur_len_end)) - 1;
    } else {
        end = std::stoll(finish.substr(0, base_cur_len_end));
        for (int i = base_cur_len_end; i < finish.length(); i += base_cur_len_end) {
            int group = std::stoll(finish.substr(i, base_cur_len_end));
            if (end > group) {
                end--;
                break;
            } else if (end < group) {
                break;
            }
        }
    }

    // std::cout << "[" << numbers[i] << " -> " << numbers[i + 1] << "]\n";
    // std::cout << "[" << begin << " -> " << end << "]\n";
    if (begin > end) {
        // std::cout << "range skipped \n";
        return 0;
    }

    // std::cout << "num digits: ";

    for (int i = std::to_string(begin).length(); i <= std::to_string(end).length(); i++) {
        // std::cout << i << " ";
        long long mult = (pow(10, i * rep) - 1) / (pow(10, i) - 1);
        int first = pow(10, i - 1);
        int last = 10 * first - 1;
        if (i == std::to_string(begin).length()) first = begin;
        if (i == std::to_string(end).length()) last = end;

        ans += 1LL * (mult) * ((first + last) * (last - first + 1)) / 2;
    }

    return ans;
}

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
    std::vector<int> primes1 = {2, 3, 5, 7, 11, 13};
    std::vector<int> primes2 = {6, 10, 14, 15};

    for (int i = 0; i < numbers.size(); i += 2) {
        for (int& x : primes1) {
            ans += ans_given_repetitions(numbers[i], numbers[i + 1], x);
        }

        for (int& x : primes2) {
            ans -= ans_given_repetitions(numbers[i], numbers[i + 1], x);
        }
    }

    std::cout << ans;
}

// I spent a long time thinking how can I do this without storing the numbers since I dont want some rootn  + cuberootn an so on complexity.
// brought it down to log range_size just like I did in first part
// inclusion exclusion for the win