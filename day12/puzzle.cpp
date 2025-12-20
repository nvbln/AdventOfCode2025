#include <iostream>
#include <vector>
#include <cmath>
#include <algorithm>
#include <numeric>

int main() {
    std::string inputLine;

    int countFits = 0;

    while(getline(std::cin, inputLine)) {
        if (inputLine.length() <= 0) {
            continue;
        }
    
        // Skip the pieces for now.
        if (inputLine.length() <= 5) {
            continue;
        }

        std::vector<int> grid = {std::stoi(inputLine.substr(0, 2)), std::stoi(inputLine.substr(3, 2))};
        int gridSize = grid[0] * grid[1];
        std::vector<int> numPresents = {
            std::stoi(inputLine.substr(8, 2)),
            std::stoi(inputLine.substr(10, 2)),
            std::stoi(inputLine.substr(13, 2)),
            std::stoi(inputLine.substr(16, 2)),
            std::stoi(inputLine.substr(19, 2)),
            std::stoi(inputLine.substr(22, 2))
        };

        int availableSpace = std::floor(grid[0] / 3) * std::floor(grid[1] / 3);
        int numSquares = std::accumulate(numPresents.begin(), numPresents.end(), 0);
#ifdef DEBUG
        std::cout << "Grid size: " << gridSize;
        std::cout << ". Available space for 9x9 squares: " << availableSpace;
        std::cout << " Num squares: " << numSquares << '\n'; 
#endif

        if (availableSpace > numSquares) {
            countFits++;
        }
    }

    std::cout << "Number that fits: " << countFits << '\n';

    return 0;
}

