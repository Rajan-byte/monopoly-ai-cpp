
#include "AIPlayer.h"
#include <iostream>

using namespace std;

AIPlayer::AIPlayer(AIPersonality personality)
    : personality(personality)
{
}

string AIPlayer::getPersonalityName() const
{
    if (personality == AIPersonality::AGGRESSIVE)
    {
        return "Aggressive";
    }

    return "Conservative";
}

int AIPlayer::countOwnedProperties(
    const Player& player,
    const Board& board) const
{
    int count = 0;

    for (int i = 0; i < board.getBoardSize(); i++)
    {
        if (board.getPropertyOwner(i) == player.getId())
        {
            count++;
        }
    }

    return count;
}

bool AIPlayer::shouldBuyProperty(
    const Player& player,
    const Board& board,
    int position) const
{
    const BoardSpace& property = board.getSpace(position);

    if (property.type != SpaceType::PROPERTY ||
        board.getPropertyOwner(position) != 0 ||
        property.price <= 0)
    {
        return false;
    }

    int balance = player.getMoney();

    int remainingMoney = balance - property.price;

    int ownedProperties =
        countOwnedProperties(player, board);

    double rentReturn =
        static_cast<double>(property.rent) /
        property.price * 100.0;

    cout << "\n--- AI DECISION ANALYSIS ---\n";

    cout << "Personality: "
         << getPersonalityName() << endl;

    cout << "Current balance: $"
         << balance << endl;

    cout << "Property price: $"
         << property.price << endl;

    cout << "Potential rent: $"
         << property.rent << endl;

    cout << "Properties already owned: "
         << ownedProperties << endl;

    cout << "Remaining cash after purchase: $"
         << remainingMoney << endl;

    cout << "Rent-to-price ratio: "
         << rentReturn << "%\n";

    if (!player.canAfford(property.price))
    {
        cout << "AI reasoning: Cannot afford property.\n";

        return false;
    }

    if (personality == AIPersonality::AGGRESSIVE)
    {
        if (remainingMoney >= 150)
        {
            cout << "AI reasoning: Willing to take risks "
                 << "to acquire more properties.\n";

            return true;
        }

        cout << "AI reasoning: Cash reserve too low.\n";

        return false;
    }

    // Conservative personality
    if (remainingMoney < 500)
    {
        cout << "AI reasoning: Must maintain "
             << "a $500 cash reserve.\n";

        return false;
    }

    if (rentReturn >= 5.0 || ownedProperties < 2)
    {
        cout << "AI reasoning: Property provides "
             << "acceptable value.\n";

        return true;
    }

    cout << "AI reasoning: Property is not "
         << "profitable enough.\n";

    return false;
}

int AIPlayer::getMinimumCashReserve() const
{
    if (personality == AIPersonality::AGGRESSIVE)
    {
        return 150;
    }

    return 500;
}

int AIPlayer::calculatePurchaseOffer(
    const BoardSpace& property) const
{
    if (personality == AIPersonality::AGGRESSIVE)
    {
        return property.price * 110 / 100;
    }

    return property.price * 90 / 100;
}

int AIPlayer::calculateMaximumOffer(
    const BoardSpace& property) const
{
    if (personality == AIPersonality::AGGRESSIVE)
    {
        return property.price * 140 / 100;
    }

    return property.price * 110 / 100;
}

int AIPlayer::calculateSellingPrice(
    const BoardSpace& property) const
{
    if (personality == AIPersonality::AGGRESSIVE)
    {
        return property.price * 140 / 100;
    }

    return property.price * 120 / 100;
}
AIPersonality AIPlayer::getPersonality() const
{
    return personality;
}

void AIPlayer::setPersonality(
    AIPersonality newPersonality)
{
    personality = newPersonality;
}