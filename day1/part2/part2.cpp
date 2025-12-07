#include "functions.h"
#include <iostream>
#include <vector>

int main() {
    std::string lineInput;
    std::vector<char> directions;
    std::vector<int> distances;

    int dial = 50;
    int timesZero = 0;
    
    while (getline(std::cin, lineInput)) {
        if (lineInput.length() > 0) {
        directions.push_back(lineInput[0]);
            distances.push_back(std::stoi(lineInput.substr(1, lineInput.length())));
        }
    }

    for (int i = 0; i < directions.size(); i++) {
        DialState dialState = turnDial(dial, directions[i], distances[i]);
        timesZero += dialState.timesHitZero;
        dial = dialState.endNumber;

        if (dial == 0) {
            timesZero++;
        }

#ifdef DEBUG
        std::cout << directions[i] << distances[i] << " -> dial at: " << dial << "." << '\n';
#endif
    }

    std::cout << "Password: " << timesZero << '\n';

    return 0;
}
