
#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using i128 = __int128_t;

using Range = pair<ll, ll>;

const vector<int> primes1 = {2, 3, 5, 7, 11, 13};
const vector<int> primes2 = {6, 10, 14, 15};

// ----------------------------------------
// Brute force
// ----------------------------------------

bool is_invalid(ll x) {
    string s = to_string(x);
    int n = s.size();

    for (int d = 1; d <= n / 2; d++) {
        if (n % d != 0) continue;

        bool valid = true;

        for (int i = d; i < n; i++) {
            if (s[i] != s[i % d]) {
                valid = false;
                break;
            }
        }

        if (valid) return true;
    }

    return false;
}

i128 brute_force(const vector<Range>& ranges) {
    i128 ans = 0;

    for (auto [L, R] : ranges) {
        for (ll x = L; x <= R; x++) {
            if (is_invalid(x)) {
                ans += x;
            }
        }
    }

    return ans;
}

// ----------------------------------------
// Optimized approach
// ----------------------------------------

i128 ans_given_repetitions(ll L, ll R, int rep) {
    i128 ans = 0;

    int D = to_string(R).length();

    for (int d = 1; d * rep <= D; d++) {
        ll power = 1;

        for (int j = 0; j < d; j++)
            power *= 10;

        ll mult = 0;
        ll cur = 1;

        for (int j = 0; j < rep; j++) {
            mult += cur;
            cur *= power;
        }

        ll lo = max(power / 10, (L + mult - 1) / mult);
        ll hi = min(power - 1, R / mult);

        if (lo > hi) continue;

        i128 count = hi - lo + 1;
        i128 sum = (i128)(lo + hi) * count / 2;

        ans += (i128)mult * sum;
    }

    return ans;
}

i128 optimized(const vector<Range>& ranges) {
    i128 ans = 0;

    for (auto [L, R] : ranges) {
        for (int p : primes1)
            ans += ans_given_repetitions(L, R, p);

        for (int p : primes2)
            ans -= ans_given_repetitions(L, R, p);
    }

    return ans;
}

// ----------------------------------------
// Utilities
// ----------------------------------------

string to_string_i128(i128 x) {
    if (x == 0) return "0";

    bool neg = x < 0;
    if (neg) x = -x;

    string s;

    while (x > 0) {
        s += char('0' + x % 10);
        x /= 10;
    }

    if (neg) s += '-';

    reverse(s.begin(), s.end());
    return s;
}

vector<Range> read_ranges() {
    string input;
    cin >> input;

    vector<Range> ranges;
    stringstream ss(input);

    string token;

    while (getline(ss, token, ',')) {
        size_t pos = token.find('-');

        ll L = stoll(token.substr(0, pos));
        ll R = stoll(token.substr(pos + 1));

        ranges.push_back({L, R});
    }

    return ranges;
}

// ----------------------------------------
// Main
// ----------------------------------------

int main() {
    freopen("day02/input.txt", "r", stdin);

    vector<Range> ranges = read_ranges();

    auto start1 = chrono::high_resolution_clock::now();
    i128 brute = brute_force(ranges);
    auto end1 = chrono::high_resolution_clock::now();

    auto start2 = chrono::high_resolution_clock::now();
    i128 fast = optimized(ranges);
    auto end2 = chrono::high_resolution_clock::now();

    double brute_time =
        chrono::duration<double, milli>(end1 - start1).count();

    double fast_time =
        chrono::duration<double, milli>(end2 - start2).count();

    cout << "Brute force answer: " << to_string_i128(brute) << '\n';
    cout << "Optimized answer:   " << to_string_i128(fast) << '\n';

    cout << "\nAnswers match: " << boolalpha << (brute == fast) << '\n';

    cout << fixed << setprecision(3);

    cout << "\nBrute force time: " << brute_time << " ms\n";
    cout << "Optimized time:   " << fast_time << " ms\n";

    if (fast_time > 0)
        cout << "Speedup:          " << brute_time / fast_time << "x\n";
}
