
#ifndef PLAYER_H
#define PLAYER_H

#include <string>

class Player
{
private:
    int id;
    std::string name;
    int money;
    bool computerControlled;

public:
    Player(int id, std::string name, bool computerControlled);

    int getId() const;
    std::string getName() const;
    int getMoney() const;
    bool isComputer() const;

    void addMoney(int amount);
    bool deductMoney(int amount);
    bool canAfford(int amount) const;

    void displayInfo() const;
    void setMoney(int amount0);
};

#endif
