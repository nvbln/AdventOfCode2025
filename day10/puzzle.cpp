#include <iostream>
#include <vector>
#include <z3++.h>

#include "functions.h"

int main() {
    std::string inputLine;

    int totalPresses = 0;
    int totalJoltagePresses = 0;

    while(getline(std::cin, inputLine)) {
        if (inputLine.length() <= 0) {
            continue;
        }

        // Part 1: Solve using BFS
        std::string goalState = extractGoalStateFromLine(inputLine);
        std::vector<std::vector<int>> buttons = extractButtonsFromLine(inputLine);

        int presses = findLeastNumPressesToGoalState(goalState, buttons);
        totalPresses += presses;

        // Part 2: Solve using Z3-Solver
        z3::context context;
        z3::optimize solver(context);

        std::vector<int> joltageGoalState = extractJoltageGoalStateFromLine(inputLine);
        std::vector<std::vector<int>> matrix = convertButtonsToMatrix(buttons, joltageGoalState);
        std::vector<z3::expr> x;
        z3::expr sum = context.int_val(0);
        for (int i = 0; i < matrix[0].size(); i++) {
            // Add the variables as positive integers.
            z3::expr var = context.int_const(("x" + std::to_string(i)).c_str());
            x.push_back(var);
            solver.add(var >= 0);
            sum = sum + var;
        }
        solver.minimize(sum);

        for (int i = 0; i < matrix.size(); i++) {
            z3::expr row = context.int_val(0);
            for (int j = 0; j < matrix[i].size(); j++) {
                row = row + matrix[i][j] * x[j];
            }
            solver.add(row == joltageGoalState[i]);
        }

        if (solver.check() == z3::sat) {
            z3::model model = solver.get_model();

            int joltagePresses = model.eval(sum).get_numeral_int();
            totalJoltagePresses += joltagePresses;
        } else {
            std::cout << "Model could not be satisfied\n";
        }
    }

    std::cout << "Total presses: " << totalPresses << '\n';
    std::cout << "Total joltage presses: " << totalJoltagePresses << '\n';

    return 0;
}

