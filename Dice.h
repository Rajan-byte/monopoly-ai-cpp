
#ifndef DICE_H
#define DICE_H

#include <random>

struct DiceRoll
{
    int first;
    int second;

    int getTotal() const;
    bool isDouble() const;
};

class Dice
{
private:
    std::mt19937 generator;
    std::uniform_int_distribution<int> distribution;

public:
    Dice();

    DiceRoll roll();
};

#endif
