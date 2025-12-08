#include <algorithm>
#include <iostream>
#include <vector>
#include "functions.h"

std::vector<int> convertNumberStringToNumberVector(std::string numberString) {
    std::vector<int> numbers;
    for (char number : numberString) {
        numbers.push_back(number - '0');
    }

    return numbers;
}

long long convertTwoNumbersToOne(long long a, long long b) {
    return (a * 10) + b;
}

long long extractHighestNumberFromBank(std::vector<int> numbers, int numberLength) {
    int maxIndex = -1;
    long long highestNumber = 0;
    for (int i = 0; i < numberLength; i++) {
        int borderLeft = maxIndex + 1;
        int borderRight = numberLength - (i + 1);
        maxIndex = std::distance(numbers.begin(), std::max_element(numbers.begin() + borderLeft, numbers.end() - borderRight));
        highestNumber = convertTwoNumbersToOne(highestNumber, numbers[maxIndex]);
    }

#ifdef DEBUG
    std::cout << highestNumber << '\n';
#endif

    return highestNumber;
}
