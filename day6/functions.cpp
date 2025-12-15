#include <iostream>
#include <vector>
#include <cctype>

bool isOnlyWhitespace(const std::string str) {
    for (char c : str) {
        if (!std::isspace(c)) {
            return false;
        }
    }
    
    return true;
}        

std::vector<std::string> splitStringByWhitespace(std::string str) {
    std::vector<std::string> tokens;
    size_t posStart = 0;
    size_t posEnd = 0;
    
    while((posEnd = str.find(" ", posStart)) != std::string::npos) {
        std::string currentSubString = str.substr(posStart, posEnd - posStart);
        if (!isOnlyWhitespace(currentSubString)) {
            tokens.push_back(currentSubString);
        }
        posStart = posEnd + 1;
    }

    if (!isOnlyWhitespace(str.substr(posStart))) {
        tokens.push_back(str.substr(posStart));
    }

    return tokens;
}

std::vector<int> extractNumbersFromLine(std::string line) {
    std::vector<int> numbers;
    std::vector<std::string> tokens = splitStringByWhitespace(line);
    for (std::string token : tokens) {
#ifdef DEBUG
        std::cout << "Token: " << token << ".\n";
#endif
        numbers.push_back(std::stoi(token));
    }

    return numbers;
}

long calculateSum(std::vector<int> numbers) {
    long sum = 0;
    for (int number : numbers) {
        sum += number;
    }

    return sum;
}

long calculateMultiplication(std::vector<int> numbers) {
    long result = 1;
    for (int number : numbers) {
        result *= number; 
    }

    return result;
}

std::vector<int> extractColumnFromDoubleVector(std::vector<std::vector<int>> matrix, int columnIndex) {
    std::vector<int> columnVector;

    for (int i = 0; i < matrix.size(); i++) {
        columnVector.push_back(matrix[i][columnIndex]);
    }

    return columnVector;
}

std::vector<std::vector<char>> convertLinesToColumns(std::vector<std::string> lines) {
    std::vector<std::vector<char>> columns; 

    for (int i = 0; i < lines.size(); i++) {
        for (int j = 0; j < lines[i].size(); j++) {
            if (i == 0) {
                columns.push_back({lines[i][j]});
            } else {
                columns[j].push_back(lines[i][j]);
            }
        }
    }

    return columns;
}

int convertCharVectorToNumber(std::vector<char> charVector) {
    int number = 0;

    std::string str(charVector.begin(), charVector.end());
    if (isOnlyWhitespace(str)) {
        return -1;
    }

    for (char chr : charVector) {
        if (chr != ' ' and chr != '\n') {
            number = (number * 10) + (int) chr - (int) '0';
        }
    }

    return number;
}

std::vector<std::vector<int>> organiseColumnsIntoSums(std::vector<int> columns) {
    std::vector<std::vector<int>> sums;
    for (int column : columns) {
        // If there is an empty column (indicated by -1), that means a new sum.
        if (column == -1) {
            sums.push_back({});
        } else {
            if (!sums.empty()) {
                sums.back().push_back(column);
            } else {
                sums.push_back({column});
            }
        }
    }

    return sums;
}
