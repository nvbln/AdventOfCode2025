#ifndef FUNCTIONS_H
#define FUNCTIONS_H

#include <iostream>
#include <vector>
#include <z3++.h>

struct Node {
    std::string state;
    int buttonPresses;
};

std::string extractGoalStateFromLine(std::string input);

std::vector<int> extractJoltageGoalStateFromLine(std::string input);

std::vector<std::vector<int>> extractButtonsFromLine(std::string input);

std::vector<int> extractArrayFromString(std::string arrayString);

std::string applyButtonToState(std::string state, std::vector<int> button);

std::string getEmptyState(std::string goalState);

int findLeastNumPressesToGoalState(std::string goalState, std::vector<std::vector<int>> buttons);

std::vector<std::vector<int>> convertButtonsToMatrix(std::vector<std::vector<int>> buttons, std::vector<int> goalState);

#endif
