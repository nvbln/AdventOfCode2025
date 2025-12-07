#include <iostream>
#include <vector>

// Simulates a dial
int turnDial(int dial, char direction, int distance) {
    // Get rid of the insignificant part
    distance = distance % 100;
    if (direction == 'L') {
        dial = dial - distance;
        if (dial < 0) {
            dial = 100 - std::abs(dial);
        } 
    } else {
        dial = dial + distance;
        if (dial > 99) {
            dial = dial - 100;
        }
    }

    return dial;
}

int main() {
    std::string lineInput;
    std::vector<char> directions;
    std::vector<int> distances;

    int timesZero = 0;
    int dial = 50;
    
    while (getline(std::cin, lineInput)) {
        if (lineInput.length() > 0) {
        directions.push_back(lineInput[0]);
            distances.push_back(std::stoi(lineInput.substr(1, lineInput.length())));
        }
    }

    for (int i = 0; i < directions.size(); i++) {
        dial = turnDial(dial, directions[i], distances[i]);
        if (dial == 0) {
            timesZero++;
        }

        std::cout << directions[i] << distances[i] << " -> dial at: " << dial << "." << '\n';
    }

    std::cout << "Password: " << timesZero << '\n';

    return 0;
}
