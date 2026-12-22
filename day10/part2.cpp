#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <iostream>
#include <string>
#include <utility>
#include <vector>

#ifndef OR_PROTO_DLL
#define OR_PROTO_DLL
#endif
#include "ortools/linear_solver/linear_solver.h"

using namespace std;
using operations_research::MPSolver;
using operations_research::MPVariable;

// Extract all nonnegative integers from a string.
vector<int> parse_numbers(const string& text) {
    vector<int> numbers;
    int value = 0;
    bool found_digit = false;

    for (char ch : text) {
        if (ch >= '0' && ch <= '9') {
            value = value * 10 + (ch - '0');
            found_digit = true;
        } else if (found_digit) {
            numbers.push_back(value);
            value = 0;
            found_digit = false;
        }
    }

    if (found_digit)
        numbers.push_back(value);

    return numbers;
}

int main() {
    freopen("input.txt", "r", stdin);

    string line;
    int64_t answer = 0;

    while (getline(cin, line)) {
        if (line.empty())
            continue;

        // Locate the indicator and joltage sections.
        size_t indicator_start = line.find('[');
        size_t indicator_end = line.find(']', indicator_start);
        size_t joltage_start = line.find('{');
        size_t joltage_end = line.find('}', joltage_start);

        if (indicator_start == string::npos ||
            indicator_end == string::npos ||
            joltage_start == string::npos ||
            joltage_end == string::npos) {
            cerr << "Invalid line: " << line << '\n';
            continue;
        }

        int num_counters =
            static_cast<int>(indicator_end - indicator_start - 1);

        // Parse target joltages.
        string joltage_text = line.substr(
            joltage_start + 1,
            joltage_end - joltage_start - 1);

        vector<int> joltages = parse_numbers(joltage_text);

        if (joltages.size() != static_cast<size_t>(num_counters)) {
            cerr << "Invalid joltage count: " << line << '\n';
            continue;
        }

        // Parse button configurations.
        vector<vector<int>> buttons;

        size_t button_start = line.find('(', indicator_end);

        while (button_start != string::npos &&
               button_start < joltage_start) {
            size_t button_end = line.find(')', button_start);

            if (button_end == string::npos ||
                button_end >= joltage_start) {
                break;
            }

            string button_text = line.substr(
                button_start + 1,
                button_end - button_start - 1);

            vector<int> button(num_counters, 0);

            for (int counter : parse_numbers(button_text)) {
                if (counter >= 0 && counter < num_counters)
                    ++button[counter];
            }

            buttons.push_back(std::move(button));

            button_start = line.find('(', button_end + 1);
        }

        // Create the integer programming solver.
        MPSolver solver(
            "joltage_solver",
            MPSolver::SCIP_MIXED_INTEGER_PROGRAMMING);

        // Upper bound for each button variable.
        int maximum_button_presses = 0;

        for (int joltage : joltages) {
            maximum_button_presses =
                max(maximum_button_presses, joltage);
        }

        // Create integer variables.
        vector<const MPVariable*> presses;

        for (size_t i = 0; i < buttons.size(); i++) {
            presses.push_back(
                solver.MakeIntVar(
                    0,
                    maximum_button_presses,
                    "button_" + to_string(i)));
        }

        // Add joltage equality constraints.
        for (int counter = 0; counter < num_counters; counter++) {
            auto* constraint = solver.MakeRowConstraint(
                joltages[counter],
                joltages[counter]);

            for (size_t button = 0; button < buttons.size(); button++) {
                constraint->SetCoefficient(
                    presses[button],
                    buttons[button][counter]);
            }
        }

        // Minimize total button presses.
        auto* objective = solver.MutableObjective();

        for (const MPVariable* variable : presses)
            objective->SetCoefficient(variable, 1);

        objective->SetMinimization();

        // Solve.
        MPSolver::ResultStatus status = solver.Solve();

        if (status == MPSolver::OPTIMAL) {
            int64_t minimum_presses = static_cast<int64_t>(
                llround(solver.Objective().Value()));

            answer += minimum_presses;

            // cerr << "Minimum presses: " << minimum_presses << '\n';
        } else {
            cerr << "No optimal solution for line: "
                 << line << '\n';
        }
    }

    cout << answer << '\n';

    return 0;
}
