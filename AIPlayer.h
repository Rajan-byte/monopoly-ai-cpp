
#ifndef AIPLAYER_H
#define AIPLAYER_H

#include "Player.h"
#include "Board.h"
#include <string>

enum class AIPersonality
{
    AGGRESSIVE,
    CONSERVATIVE
};

class AIPlayer
{
private:
    AIPersonality personality;

    int countOwnedProperties(
        const Player& player,
        const Board& board) const;

public:
    AIPlayer(AIPersonality personality);

    std::string getPersonalityName() const;

    bool shouldBuyProperty(
        const Player& player,
        const Board& board,
        int position) const;
        int getMinimumCashReserve() const;

AIPersonality getPersonality() const;

void setPersonality(AIPersonality newPersonality);
int calculatePurchaseOffer(
    const BoardSpace& property) const;

int calculateMaximumOffer(
    const BoardSpace& property) const;

int calculateSellingPrice(
    const BoardSpace& property) const;
};

#endif
