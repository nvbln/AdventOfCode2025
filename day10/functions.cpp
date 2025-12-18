#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>

#include "functions.h"

std::string extractGoalStateFromLine(std::string input) {
    size_t pos = input.find("]");
    return input.substr(1, pos - 1);
}

std::vector<std::vector<int>> extractButtonsFromLine(std::string input) {
    std::vector<std::vector<int>> buttons;
    size_t pos = input.find("(");

    while (pos != std::string::npos) {
        input = input.substr(pos+1);
        size_t endPos = input.find(")");
        std::string inputArray = input.substr(0, endPos);
        buttons.push_back(extractArrayFromString(inputArray));
        
        // Remove processed button from string.
        input = input.substr(endPos + 1);
        pos = input.find("(");
    }

    return buttons;
}

std::vector<int> extractJoltageGoalStateFromLine(std::string input) {
    std::vector<int> buttons;
    size_t pos = input.find("{");
    size_t endPos = input.find("}");
    input = input.substr(pos + 1, endPos - (pos + 1));
    
    return extractArrayFromString(input);
}

std::vector<int> extractArrayFromString(std::string arrayString) {
    std::vector<int> numbers;
    size_t pos = arrayString.find(",");

    while (pos != std::string::npos) {
        int number = std::stoi(arrayString.substr(0, pos));
        numbers.push_back(number);

        // Remove processed number from string.
        arrayString = arrayString.substr(pos+1);
        pos = arrayString.find(",");
    }

    numbers.push_back(std::stoi(arrayString));

    return numbers;
}

std::string applyButtonToState(std::string state, std::vector<int> button) {
    for (int ind : button) {
        if (state[ind] == '.') {
            state[ind] = '#';
        } else if (state[ind] == '#') {
            state[ind] = '.';
        }
    }
    
    return state;
}

std::string getEmptyState(std::string goalState) {
    for (int i = 0; i < goalState.size(); i++) {
        goalState[i] = '.';
    }
    
    return goalState;
}

int findLeastNumPressesToGoalState(std::string goalState, std::vector<std::vector<int>> buttons) {
    std::queue<Node> q;
    q.push(Node{getEmptyState(goalState), 0});

    while(!q.empty()) {
        Node node = q.front(); // Retrieves item.
        q.pop(); // Removes item.
        for (std::vector<int> button : buttons) {
            std::string newState = applyButtonToState(node.state, button); 
            int presses = node.buttonPresses + 1;
            if (newState == goalState) {
                return presses;
            }

            q.push(Node{newState, presses});
        }
    }

    // Couldn't find goal.
    // This theoretically shouldn't be reachable.
    return -1;
}

std::vector<std::vector<int>> convertButtonsToMatrix(std::vector<std::vector<int>> buttons, std::vector<int> goalState) {
    std::vector<std::vector<int>> matrix(goalState.size(), std::vector<int>(buttons.size(), 0));
    for (int i = 0; i < buttons.size(); i++) {
        for (int num : buttons[i]) {
            matrix[num][i] = 1;
        }
    }

    return matrix;
}
