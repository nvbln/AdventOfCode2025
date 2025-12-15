#include <iostream>
#include <vector>

#include "functions.h"

int main() {
    std::string inputLine;

    std::vector<std::string> allNumberLines;
    std::vector<std::string> operators;

    long totalSum = 0;

    while(getline(std::cin, inputLine)) {
        if (inputLine.length() <= 0) {
            continue;
        }

        if (inputLine[0] == '*' || inputLine[0] == '+') {
            operators = splitStringByWhitespace(inputLine);
        } else {
            allNumberLines.push_back(inputLine);
        }
    }

    std::vector<std::vector<char>> allColumns = convertLinesToColumns(allNumberLines);
    std::vector<int> allNumberColumns;

    for (std::vector<char> column : allColumns) {
        allNumberColumns.push_back(convertCharVectorToNumber(column));

    }

    std::vector<std::vector<int>> allSums = organiseColumnsIntoSums(allNumberColumns);
    
    for (int i = 0; i < operators.size(); i++) {
        if (operators[i] == "+") {
            totalSum += calculateSum(allSums[i]);      
        } else if (operators[i] == "*") {
            totalSum += calculateMultiplication(allSums[i]);
        }
    }

    std::cout << "Grand total: " << totalSum << ".\n";

    return 0;
}

