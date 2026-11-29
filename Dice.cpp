
#include "Dice.h"

int DiceRoll::getTotal() const
{
    return first + second;
}

bool DiceRoll::isDouble() const
{
    return first == second;
}

Dice::Dice()
    : generator(std::random_device{}()),
      distribution(1, 6)
{
}

DiceRoll Dice::roll()
{
    DiceRoll result;

    result.first = distribution(generator);
    result.second = distribution(generator);

    return result;
}
