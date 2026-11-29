
#ifndef BOARD_H
#define BOARD_H

#include <vector>
#include <map>
#include "BoardSpace.h"

class Board
{
private:
    std::vector<BoardSpace> spaces;

    std::map<int, int> playerPositions;
    std::map<int, int> propertyOwners;
    std::map<int, bool> jailStatus;

    void initializeBoard();

public:
    Board();

    int getBoardSize() const;

    const BoardSpace& getSpace(int position) const;

    int getPlayerPosition(int playerId) const;
    void setPlayerPosition(int playerId, int position);
    bool movePlayer(int playerId, int steps);

    int getPropertyOwner(int position) const;
    bool setPropertyOwner(int position, int playerId);

    bool isInJail(int playerId) const;
    void setJailStatus(int playerId, bool status);

    void displayBoardSpaces() const;
    void displayASCII() const;
};

#endif
