#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <iostream>
#include <string>
#include <vector>

#ifndef OR_PROTO_DLL
#define OR_PROTO_DLL
#endif
#include "ortools/linear_solver/linear_solver.h"

using namespace std;
using operations_research::MPSolver;
using operations_research::MPVariable;

int main() {
    freopen("input.txt", "r", stdin);

    string str;
    long long answer = 0;
    vector<int> joltages;

    while (getline(cin, str)) {
        int target_number = 0;
        int num_counters = 0;
        int i = 1;

        while (str[i] != ']') {
            i++;
            num_counters++;
        }

        joltages.assign(num_counters, 0);

        std::vector<std::vector<int>> buttons;
        bool started = false;
        std::string cur_button = "";

        for (i += 1; i < str.length(); i++) {
            if (str[i] == '{') {
                break;
            } else if (str[i] == '(') {
                started = true;
                buttons.push_back(std::vector<int>(num_counters, 0));
            } else if (started) {
                if (str[i] >= '0' && str[i] <= '9') {
                    buttons[buttons.size() - 1][str[i] - '0']++;
                } else if (str[i] == ')') {
                    started = false;
                }
            }
        }
        int ptr = 0;
        for (i += 1; i < str.length(); i++) {
            if (str[i] >= '0' && str[i] <= '9') {
                joltages[ptr] *= 10;
                joltages[ptr] += str[i] - '0';
            } else {
                ptr++;
            }
        }

        // std::cerr << "line=" << str << '\n';
        // std::cerr << "num_bits=" << num_counters << '\n';

        // for (const auto& button : buttons) {
        //     std::cerr << "button:";
        //     for (int value : button)
        //         std::cerr << ' ' << value;
        //     std::cerr << '\n';
        // }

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
                 << str << '\n';
        }
    }

    cout << answer << '\n';

    return 0;
}

// I have no idea how any of this works.
// This might be considered cheating as well.
