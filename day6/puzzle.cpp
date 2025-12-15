#include <iostream>
#include <vector>

#include "functions.h"

int main() {
    std::string inputLine;

    std::vector<std::vector<int>> vertical_math;

    long totalSum = 0;

    while(getline(std::cin, inputLine)) {
        if (inputLine.length() <= 0) {
            continue;
        }

        if (inputLine[0] == '*' || inputLine[0] == '+') {
            std::vector<std::string> operators = splitStringByWhitespace(inputLine);
            for (int i = 0; i < operators.size(); i++) {
                std::vector<int> column = extractColumnFromDoubleVector(vertical_math, i);
                if (operators[i][0] == '*') {
                    totalSum += calculateMultiplication(column);
                } else if (operators[i][0] == '+') {
                    totalSum += calculateSum(column);
                }
            }
        } else {
            vertical_math.push_back(extractNumbersFromLine(inputLine)); 
        }
    }

    std::cout << "Grand total: " << totalSum << ".\n";

    return 0;
}

