
#include "Board.h"
#include <iostream>
#include <stdexcept>
#include <iomanip>
#include <string>

Board::Board()
{
    initializeBoard();

    playerPositions[1] = 0;
    playerPositions[2] = 0;

    jailStatus[1] = false;
    jailStatus[2] = false;
}

void Board::initializeBoard()
{
    spaces = {
        {"GO", SpaceType::GO, 0, 0},
        {"Mediterranean Avenue", SpaceType::PROPERTY, 60, 2},
        {"Chance", SpaceType::CHANCE, 0, 0},
        {"Baltic Avenue", SpaceType::PROPERTY, 60, 4},
        {"Income Tax", SpaceType::TAX, 0, 0},
        {"Jail", SpaceType::JAIL, 0, 0},
        {"Oriental Avenue", SpaceType::PROPERTY, 100, 6},
        {"Vermont Avenue", SpaceType::PROPERTY, 100, 6},
        {"Chance", SpaceType::CHANCE, 0, 0},
        {"Connecticut Avenue", SpaceType::PROPERTY, 120, 8},
        {"Free Parking", SpaceType::FREE_PARKING, 0, 0},
        {"St. Charles Place", SpaceType::PROPERTY, 140, 10},
        {"States Avenue", SpaceType::PROPERTY, 140, 10},
        {"Chance", SpaceType::CHANCE, 0, 0},
        {"Virginia Avenue", SpaceType::PROPERTY, 160, 12},
        {"Go To Jail", SpaceType::GO_TO_JAIL, 0, 0},
        {"Pacific Avenue", SpaceType::PROPERTY, 300, 26},
        {"Luxury Tax", SpaceType::TAX, 0, 0},
        {"Park Place", SpaceType::PROPERTY, 350, 35},
        {"Boardwalk", SpaceType::PROPERTY, 400, 50}
    };

    for (int i = 0; i < getBoardSize(); i++)
    {
        if (spaces[i].type == SpaceType::PROPERTY)
        {
            propertyOwners[i] = 0;
        }
    }
}

int Board::getBoardSize() const
{
    return static_cast<int>(spaces.size());
}

const BoardSpace& Board::getSpace(int position) const
{
    return spaces.at(position);
}

int Board::getPlayerPosition(int playerId) const
{
    return playerPositions.at(playerId);
}

void Board::setPlayerPosition(int playerId, int position)
{
    if (position < 0 || position >= getBoardSize())
    {
        throw std::out_of_range("Invalid board position.");
    }

    playerPositions.at(playerId) = position;
}

bool Board::movePlayer(int playerId, int steps)
{
    if (steps < 0)
    {
        throw std::invalid_argument("Invalid movement.");
    }

    int oldPosition = getPlayerPosition(playerId);
    int totalPosition = oldPosition + steps;

    bool passedGo = totalPosition >= getBoardSize();

    int newPosition = totalPosition % getBoardSize();

    setPlayerPosition(playerId, newPosition);

    return passedGo;
}

int Board::getPropertyOwner(int position) const
{
    auto it = propertyOwners.find(position);

    if (it != propertyOwners.end())
    {
        return it->second;
    }

    return -1;
}

bool Board::setPropertyOwner(int position, int playerId)
{
    if (propertyOwners.count(position) == 0)
    {
        return false;
    }

    if (playerId != 0 && playerPositions.count(playerId) == 0)
    {
        return false;
    }

    propertyOwners[position] = playerId;

    return true;
}

bool Board::isInJail(int playerId) const
{
    return jailStatus.at(playerId);
}

void Board::setJailStatus(int playerId, bool status)
{
    jailStatus.at(playerId) = status;
}

void Board::displayBoardSpaces() const
{
    std::cout << "\n--- Board Spaces ---\n";

    for (int i = 0; i < getBoardSize(); i++)
    {
        std::cout << i << ". " << spaces[i].name;

        if (spaces[i].type == SpaceType::PROPERTY)
        {
            std::cout << " | Price: $" << spaces[i].price;
            std::cout << " | Rent: $" << spaces[i].rent;
        }

        std::cout << std::endl;
    }
    
}

void Board::displayASCII() const
{
    const int width = 15;

    // Board positions arranged in a square.
    // -1 represents an empty interior cell.
    int layout[6][6] = {
        {0,  1,  2,  3,  4,  5},
        {19, -1, -1, -1, -1, 6},
        {18, -1, -1, -1, -1, 7},
        {17, -1, -1, -1, -1, 8},
        {16, -1, -1, -1, -1, 9},
        {15, 14, 13, 12, 11, 10}
    };

    // Short names to fit inside each board cell.
    std::vector<std::string> shortNames = {
        "GO",
        "Mediterranean",
        "Chance",
        "Baltic",
        "Income Tax",
        "Jail",
        "Oriental",
        "Vermont",
        "Chance",
        "Connecticut",
        "Free Parking",
        "St. Charles",
        "States",
        "Chance",
        "Virginia",
        "Go To Jail",
        "Pacific",
        "Luxury Tax",
        "Park Place",
        "Boardwalk"
    };

    // Helper function to display centered text.
    auto centerText = [width](std::string text)
    {
        if (text.length() > width)
        {
            text = text.substr(0, width);
        }

        int left = (width - static_cast<int>(text.length())) / 2;
        int right = width - static_cast<int>(text.length()) - left;

        return std::string(left, ' ') +
               text +
               std::string(right, ' ');
    };

    std::cout << "\n";

    for (int row = 0; row < 6; row++)
    {
        // Display the top border of each row.
        for (int col = 0; col < 6; col++)
        {
            if (layout[row][col] != -1)
            {
                std::cout << "+"
                          << std::string(width, '-');
            }
            else
            {
                std::cout << std::string(width + 1, ' ');
            }
        }

        std::cout << "+\n";

        // Each board cell contains four lines.
        for (int line = 0; line < 4; line++)
        {
            for (int col = 0; col < 6; col++)
            {
                int position = layout[row][col];

                if (position == -1)
                {
                    std::string middleText = "";

                    if (row == 2 && col == 2 && line == 1)
                    {
                        middleText = "MONOPOLY";
                    }

                    if (row == 2 && col == 3 && line == 1)
                    {
                        middleText = "GAME";
                    }

                    if (row == 3 && col == 2 && line == 1)
                    {
                        middleText = "Human vs AI";
                    }

                    // Close the left-side cell at the interior.
                    std::cout << (col == 1 ? "|" : " ")
                              << centerText(middleText);
                }
                else
                {
                    std::string content;

                    if (line == 0)
                    {
                        content = "[" +
                                  std::to_string(position) + "]";
                    }
                    else if (line == 1)
                    {
                        content = shortNames[position];
                    }
                    else if (line == 2)
                    {
                        if (spaces[position].type ==
                            SpaceType::PROPERTY)
                        {
                            int owner = getPropertyOwner(position);

                            std::string ownerName;

                            if (owner == 0)
                                ownerName = "Bank";
                            else if (owner == 1)
                                ownerName = "P1";
                            else
                                ownerName = "AI";

                            content = "$" +
                                std::to_string(spaces[position].price)
                                + " " + ownerName;
                        }
                    }
                    else if (line == 3)
                    {
                        if (getPlayerPosition(1) == position)
                        {
                            content += "P1 ";
                        }

                        if (getPlayerPosition(2) == position)
                        {
                            content += "AI";
                        }
                    }

                    std::cout << "|" << centerText(content);
                }
            }

            std::cout << "|\n";
        }
    }

    // Display the final bottom border.
    for (int col = 0; col < 6; col++)
    {
        std::cout << "+" << std::string(width, '-');
    }

    std::cout << "+\n";

    std::cout << "\nLegend:\n";
    std::cout << "P1   = Human Player\n";
    std::cout << "AI   = Computer Player\n";
    std::cout << "Bank = Unowned Property\n";
}

