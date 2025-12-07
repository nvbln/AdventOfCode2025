#ifndef FUNCTIONS_H
#define FUNCTIONS_H

struct DialState {
    int timesHitZero;
    int endNumber;
};

DialState turnDial(int dial, char direction, int distance);

#endif
