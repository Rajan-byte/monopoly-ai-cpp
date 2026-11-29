
#include <iostream>
#include <cassert>

#include "Player.h"
#include "Board.h"
#include "Dice.h"
#include "AIPlayer.h"
#include "InputUtils.h"

using namespace std;

void testPlayer()
{
    cout << "\nTesting Player class...\n";

    Player player(1, "Test Player", false);

    assert(player.getId() == 1);
    assert(player.getName() == "Test Player");
    assert(player.getMoney() == 1500);
    assert(!player.isComputer());

    player.addMoney(200);
    assert(player.getMoney() == 1700);

    assert(player.deductMoney(300));
    assert(player.getMoney() == 1400);

    assert(!player.deductMoney(2000));
    assert(player.getMoney() == 1400);

    assert(player.canAfford(500));
    assert(!player.canAfford(2000));

    player.addMoney(-100);
    assert(player.getMoney() == 1400);

    assert(!player.deductMoney(-100));
    assert(player.getMoney() == 1400);

    player.setMoney(1000);
    assert(player.getMoney() == 1000);

    cout << "Player tests PASSED!\n";
}

void testBoard()
{
    cout << "\nTesting Board class...\n";

    Board board;

    assert(board.getBoardSize() == 20);

    assert(board.getPlayerPosition(1) == 0);
    assert(board.getPlayerPosition(2) == 0);

    assert(board.getSpace(0).type == SpaceType::GO);

    board.setPlayerPosition(1, 5);
    assert(board.getPlayerPosition(1) == 5);

    bool passedGo = board.movePlayer(1, 4);

    assert(!passedGo);
    assert(board.getPlayerPosition(1) == 9);

    board.setPlayerPosition(1, 18);

    passedGo = board.movePlayer(1, 5);

    assert(passedGo);
    assert(board.getPlayerPosition(1) == 3);

    assert(board.getPropertyOwner(1) == 0);

    assert(board.setPropertyOwner(1, 1));
    assert(board.getPropertyOwner(1) == 1);

    assert(board.setPropertyOwner(1, 2));
    assert(board.getPropertyOwner(1) == 2);

    assert(board.setPropertyOwner(1, 0));
    assert(board.getPropertyOwner(1) == 0);

    assert(!board.setPropertyOwner(0, 1));
    assert(!board.setPropertyOwner(1, 99));

    assert(!board.isInJail(1));

    board.setJailStatus(1, true);
    assert(board.isInJail(1));

    board.setJailStatus(1, false);
    assert(!board.isInJail(1));

    cout << "Board tests PASSED!\n";
}

void testDice()
{
    cout << "\nTesting Dice class...\n";

    Dice dice;

    for (int i = 0; i < 1000; i++)
    {
        DiceRoll result = dice.roll();

        assert(result.first >= 1);
        assert(result.first <= 6);

        assert(result.second >= 1);
        assert(result.second <= 6);

        assert(result.getTotal() >= 2);
        assert(result.getTotal() <= 12);

        assert(result.getTotal() ==
               result.first + result.second);

        assert(result.isDouble() ==
               (result.first == result.second));
    }

    DiceRoll doubles = {4, 4};

    assert(doubles.isDouble());
    assert(doubles.getTotal() == 8);

    DiceRoll normal = {2, 5};

    assert(!normal.isDouble());
    assert(normal.getTotal() == 7);

    cout << "Dice tests PASSED!\n";
}

void testAIPlayer()
{
    cout << "\nTesting AIPlayer class...\n";

    Board board;

    Player computer(2, "AI Player", true);

    AIPlayer aggressive(AIPersonality::AGGRESSIVE);

    AIPlayer conservative(AIPersonality::CONSERVATIVE);

    assert(aggressive.getPersonalityName() == "Aggressive");
    assert(conservative.getPersonalityName() == "Conservative");

    assert(aggressive.getMinimumCashReserve() == 150);
    assert(conservative.getMinimumCashReserve() == 500);

    computer.setMoney(600);

    // Boardwalk costs $400.
    assert(aggressive.shouldBuyProperty(
        computer, board, 19));

    assert(!conservative.shouldBuyProperty(
        computer, board, 19));

    computer.setMoney(100);

    assert(!aggressive.shouldBuyProperty(
        computer, board, 19));

    const BoardSpace& property = board.getSpace(19);

    assert(aggressive.calculatePurchaseOffer(property) == 440);
    assert(conservative.calculatePurchaseOffer(property) == 360);

    assert(aggressive.calculateMaximumOffer(property) == 560);
    assert(conservative.calculateMaximumOffer(property) == 440);

    assert(aggressive.calculateSellingPrice(property) == 560);
    assert(conservative.calculateSellingPrice(property) == 480);

    aggressive.setPersonality(AIPersonality::CONSERVATIVE);

    assert(aggressive.getPersonalityName() == "Conservative");

    cout << "AIPlayer tests PASSED!\n";
}

void testInputUtils()
{
    cout << "\nTesting InputUtils...\n";

    assert(trimInput("  hello  ") == "hello");
    assert(trimInput("   ") == "");
    assert(trimInput("") == "");
    assert(trimInput("  1  ") == "1");

    assert(normalizeInput(" y ") == "Y");
    assert(normalizeInput(" n ") == "N");
    assert(normalizeInput(" 7 ") == "7");
    assert(normalizeInput("hello") == "HELLO");

    cout << "InputUtils tests PASSED!\n";
}

int main()
{
    cout << "================================\n";
    cout << "     MONOPOLY FUNCTION TESTS\n";
    cout << "================================\n";

    testPlayer();
    testBoard();
    testDice();
    testAIPlayer();
    testInputUtils();

    cout << "\n================================\n";
    cout << "ALL FUNCTION TESTS PASSED!\n";
    cout << "================================\n";

    return 0;
}
