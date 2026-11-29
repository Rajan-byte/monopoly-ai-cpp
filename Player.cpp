
#include "Player.h"
#include <iostream>

Player::Player(int id, std::string name, bool computerControlled)
{
    this->id = id;
    this->name = name;
    this->money = 1500;
    this->computerControlled = computerControlled;
}

int Player::getId() const
{
    return id;
}

std::string Player::getName() const
{
    return name;
}

int Player::getMoney() const
{
    return money;
}

bool Player::isComputer() const
{
    return computerControlled;
}

void Player::addMoney(int amount)
{
    if (amount > 0)
    {
        money += amount;
    }
}

bool Player::deductMoney(int amount)
{
    if (canAfford(amount))
    {
        money -= amount;
        return true;
    }

    return false;
}

bool Player::canAfford(int amount) const
{
    return amount >= 0 && money >= amount;
}

void Player::displayInfo() const
{
    std::cout << "Player: " << name << std::endl;
    std::cout << "Balance: $" << money << std::endl;
    std::cout << "Type: "
              << (computerControlled ? "Computer" : "Human")
              << std::endl;
}
void Player::setMoney(int amount)
{
    if (amount >= 0)
    {
        money = amount;
    }
}