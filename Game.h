
#ifndef GAME_H
#define GAME_H

#include "Player.h"
#include "Board.h"
#include "Dice.h"
#include <random>
#include "AIPlayer.h"
class Game
{
private:
    Player human;
    Player computer;

    Board board;
    Dice dice;
    AIPlayer ai;

    bool gameOver;
    int roundNumber;

    std::mt19937 chanceGenerator;

    void takeTurn(Player& player);
    void handleProperty(Player& player);

    bool buyProperty(Player& player, int position);
    void payRent(Player& player, int position);
    void declareBankruptcy(Player& player);

    void handleSpace(Player& player);
    void handleChance(Player& player);
    void handleTax(Player& player, int amount);
    void sendToJail(Player& player);

    // Game menu functions
    void displayGameMenu() const;
    void displayPlayerInformation() const;
    void displayPropertyOwnership() const;
    void playRound();
    // Property trading functions
bool transferProperty(
    Player& seller,
    Player& buyer,
    int position,
    int amount);

void offerAITrade();

void humanTrade();

bool readPositiveInteger(int& value);

public:
    Game(std::string playerName, AIPersonality personality);

    void start();
    bool saveGame() const;

bool loadGame();
};

#endif
