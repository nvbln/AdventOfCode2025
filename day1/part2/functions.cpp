#include "functions.h"
#include <iostream>
#include <vector>

// Simulates a dial
DialState turnDial(int dial, char direction, int distance) {
    int timesZero = 0;

    int remainder = distance % 100;
    timesZero += (distance - remainder) / 100;

    if ((distance - remainder) / 100) {
#ifdef DEBUG
        std::cout << "Came across zero " << (distance - remainder) / 100 << " times \n";
#endif
    }

    distance = distance % 100;
    if (direction == 'L') {
        dial = dial - distance;
        if (dial < 0) {
            if (dial + distance != 0) {
                timesZero++;
#ifdef DEBUG
                std::cout << "Came across 0!\n";
#endif
            }
            dial = 100 - std::abs(dial);
        } 
    } else {
        dial = dial + distance;
        if (dial > 99) {
            dial = dial - 100;
            if (dial != 0) {
                timesZero++;
#ifdef DEBUG
                std::cout << "Came across 0!\n";
#endif
            }
        }
    }

    return {timesZero, dial};
}
