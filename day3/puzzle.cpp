#include <iostream>
#include "functions.h"

int main() {
    std::string inputLine;

    long long totalSum = 0;

    while(getline(std::cin, inputLine)) {
        if (inputLine.length() <= 0) {
            continue;
        }

        std::vector<int> numbers = convertNumberStringToNumberVector(inputLine);
        long long highestNumber = extractHighestNumberFromBank(numbers, 12);

        totalSum += highestNumber;
    }

    std::cout << totalSum << '\n';

    return 0;
}
