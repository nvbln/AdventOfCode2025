#ifndef FUNCTIONS_H
#define FUNCTIONS_H

#include <iostream>
#include <vector>

bool isOnlyWhitespace(const std::string str);

std::vector<std::string> splitStringByWhitespace(std::string str);

std::vector<int> extractNumbersFromLine(std::string line);

long calculateSum(std::vector<int> numbers);

long calculateMultiplication(std::vector<int> numbers);

std::vector<int> extractColumnFromDoubleVector(std::vector<std::vector<int>> matrix, int columnIndex);

std::vector<std::vector<char>> convertLinesToColumns(std::vector<std::string> lines);

int convertCharVectorToNumber(std::vector<char> charVector);

std::vector<std::vector<int>> organiseColumnsIntoSums(std::vector<int> columns);

#endif
