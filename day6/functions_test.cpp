#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include <doctest/doctest.h>

#include "functions.h"

TEST_CASE("Test if various characters are detected as whitespace") {
    CHECK(isOnlyWhitespace("   "));
    CHECK(isOnlyWhitespace("    "));
    CHECK(isOnlyWhitespace("\n\n"));
    CHECK(isOnlyWhitespace(""));
    CHECK(isOnlyWhitespace("\0"));
    CHECK(isOnlyWhitespace("\t"));

    CHECK(!isOnlyWhitespace("fdsn"));
}

TEST_CASE("Splits the string into numbers and skips whitespace") {
    std::vector<std::string> input 
            = splitStringByWhitespace("123 321 11   34      858 23  \n");
    std::vector<std::string> expectedTokens 
            = {"123", "321", "11", "34", "858", "23"};

    CHECK(input == expectedTokens);
}

TEST_CASE("Convert numbers in string to int") {
    std::string line = "123 321 11   34      858 23";
    std::vector<int> expectedInts = {123, 321, 11, 34, 858, 23};
    CHECK(extractNumbersFromLine(line) == expectedInts);
}

TEST_CASE("Check if sum is calculated correctly") {
    std::vector<int> numbers = {1, 2, 3, 4, 5};
    CHECK(calculateSum(numbers) == 15);
}

TEST_CASE("Check if multiplication is calculated correctly") {
    std::vector<int> numbers = {1, 2, 3, 4, 5};
    CHECK(calculateMultiplication(numbers) == 120);
}

TEST_CASE("Check if columns are extracted from matrix") {
    std::vector<std::vector<int>> numberMatrix;
    for (int i = 0; i < 10; i++) {
        std::vector<int> line;
        for (int j = 0; j < 10; j++) {
            line.push_back((i * 10) + j);
        }

        numberMatrix.push_back(line);
    } 

    CHECK(extractColumnFromDoubleVector(numberMatrix, 0) == std::vector<int> {0, 10, 20, 30, 40, 50, 60, 70, 80, 90});
    CHECK(extractColumnFromDoubleVector(numberMatrix, 1) == std::vector<int> {1, 11, 21, 31, 41, 51, 61, 71, 81, 91});
}

TEST_CASE("Check if lines are split into columns") {
    std::vector<std::string> inputStrings = {
        "842 723 965 27",
        "1   32  41   1",
        "32  32  8   6 "
    };
    
    std::vector<std::vector<char>> expectedColumns = {
        std::vector<char> {'8', '1', '3'},
        std::vector<char> {'4', ' ', '2'},
        std::vector<char> {'2', ' ', ' '},
        std::vector<char> {' ', ' ', ' '},
        std::vector<char> {'7', '3', '3'},
        std::vector<char> {'2', '2', '2'},
        std::vector<char> {'3', ' ', ' '},
        std::vector<char> {' ', ' ', ' '},
        std::vector<char> {'9', '4', '8'},
        std::vector<char> {'6', '1', ' '},
        std::vector<char> {'5', ' ', ' '},
        std::vector<char> {' ', ' ', ' '},
        std::vector<char> {'2', ' ', '6'},
        std::vector<char> {'7', '1', ' '},
    };

    CHECK(convertLinesToColumns(inputStrings) == expectedColumns);
}

TEST_CASE("Check if char vectors are converted into numbers correctly") {
    CHECK(convertCharVectorToNumber({'8', '1', '3'}) == 813);
    CHECK(convertCharVectorToNumber({'4', ' ', '2'}) == 42);
    CHECK(convertCharVectorToNumber({' ', ' ', ' '}) == -1);
    CHECK(convertCharVectorToNumber({'3', ' ', ' '}) == 3);
    CHECK(convertCharVectorToNumber({'6', '1', ' '}) == 61);
}

TEST_CASE("Check if columns are correctly sorted into sums") {
    std::vector<int> inputColumns = {
        {813, 42, 2, -1, 733}
    };

    std::vector<std::vector<int>> expectedSums = {
        std::vector<int> {813, 42, 2},
        std::vector<int> {733}
    };

    CHECK(organiseColumnsIntoSums(inputColumns) == expectedSums);
}
