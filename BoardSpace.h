
#ifndef BOARDSPACE_H
#define BOARDSPACE_H

#include <string>

enum class SpaceType
{
    GO,
    PROPERTY,
    CHANCE,
    TAX,
    JAIL,
    FREE_PARKING,
    GO_TO_JAIL
};

struct BoardSpace
{
    std::string name;
    SpaceType type;
    int price;
    int rent;
};

#endif
