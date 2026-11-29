
#include "Game.h"
#include <iostream>
#include <sstream>
#include <fstream>
#include <iomanip>
#include <vector>
#include "InputUtils.h"

using namespace std;




Game::Game(string playerName, AIPersonality personality)
    : human(1, playerName, false),
      computer(2, "AI Player", true),
      ai(personality),
      gameOver(false),
      roundNumber(1),
      chanceGenerator(std::random_device{}())
{
}




bool Game::buyProperty(Player& player, int position)
{
    const BoardSpace& property = board.getSpace(position);

    if (property.type != SpaceType::PROPERTY ||
        board.getPropertyOwner(position) != 0)
    {
        return false;
    }

    if (!player.canAfford(property.price))
    {
        cout << "Not enough money to purchase this property.\n";
        return false;
    }

    if (!board.setPropertyOwner(position, player.getId()))
    {
        return false;
    }

    player.deductMoney(property.price);

    cout << player.getName()
         << " purchased " << property.name
         << " for $" << property.price << ".\n";

    return true;
}

void Game::declareBankruptcy(Player& player)
{
    gameOver = true;

    cout << "\n" << player.getName()
         << " is bankrupt!\n";

    if (player.getId() == human.getId())
    {
        cout << computer.getName() << " wins!\n";
    }
    else
    {
        cout << human.getName() << " wins!\n";
    }
}

void Game::payRent(Player& player, int position)
{
    const BoardSpace& property = board.getSpace(position);

    int ownerId = board.getPropertyOwner(position);

    if (ownerId <= 0 || ownerId == player.getId())
    {
        return;
    }

    Player& owner = (ownerId == human.getId())
                    ? human : computer;

    cout << player.getName()
         << " must pay $" << property.rent
         << " in rent to " << owner.getName()
         << ".\n";

    if (player.deductMoney(property.rent))
    {
        owner.addMoney(property.rent);

        cout << "Rent payment successful.\n";
    }
    else
    {
        cout << "Unable to pay rent.\n";

        declareBankruptcy(player);
    }
}

void Game::handleProperty(Player& player)
{
    int position = board.getPlayerPosition(player.getId());

    const BoardSpace& property = board.getSpace(position);

    int owner = board.getPropertyOwner(position);

    if (owner == 0)
    {
        cout << "\nProperty available for purchase!\n";
        cout << "Property: " << property.name << endl;
        cout << "Price: $" << property.price << endl;
        cout << "Rent: $" << property.rent << endl;

        if (!player.canAfford(property.price))
        {
            cout << "Insufficient funds.\n";
            return;
        }

        
if (player.isComputer())
{
    if (ai.shouldBuyProperty(player, board, position))
    {
        cout << "AI Decision: BUY PROPERTY\n";

        buyProperty(player, position);
    }
    else
    {
        cout << "AI Decision: DECLINE PROPERTY\n";
    }
}

        else
        {
            string choice;

            while (true)
            {
                cout << "Would you like to buy? (Y/N): ";

                if (!getline(cin, choice))
                {
                    gameOver = true;
                    return;
                }
choice = normalizeInput(choice);
                if (choice == "Y" || choice == "y")
                {
                    buyProperty(player, position);
                    break;
                }
                else if (choice == "N" || choice == "n")
                {
                    cout << "Property purchase declined.\n";
                    break;
                }
                else
                {
                    cout << "Invalid input. Enter Y or N.\n";
                }
            }
        }
    }
    else if (owner == player.getId())
    {
        cout << "You already own this property.\n";
    }
    else
    {
        payRent(player, position);
    }
}


void Game::takeTurn(Player& player)
{
    cout << "\n--- " << player.getName()
         << "'s Turn ---\n";

    // Check whether the player is in Jail.
    if (board.isInJail(player.getId()))
    {
        cout << player.getName()
             << " is in Jail and must skip this turn.\n";

        board.setJailStatus(player.getId(), false);

        cout << "Released from Jail for the next turn.\n";

        return;
    }

    
if (!player.isComputer())
{
    string input;

    while (true)
    {
        cout << "Press Enter to roll the dice...";

        if (!getline(cin, input))
        {
            gameOver = true;
            return;
        }

        if (input.empty())
        {
            break;
        }

        cout << "Invalid input. Press Enter only.\n";
    }
}


    DiceRoll result = dice.roll();

    cout << "Dice 1: " << result.first << endl;
    cout << "Dice 2: " << result.second << endl;
    cout << "Total: " << result.getTotal() << endl;

    if (result.isDouble())
    {
        cout << "Rolled doubles!\n";
    }

    bool passedGo = board.movePlayer(
        player.getId(), result.getTotal());

    if (passedGo)
    {
        player.addMoney(200);

        cout << "Passed GO! Received $200.\n";
    }

    int position = board.getPlayerPosition(player.getId());

    const BoardSpace& space = board.getSpace(position);

    cout << "Landed on: " << space.name << endl;

    // Handle the space where the player landed.
    handleSpace(player);

    cout << "Current balance: $"
         << player.getMoney() << endl;
}



void Game::start()
{
    cout << "\nGame session started!\n";

    displayPlayerInformation();

    board.displayASCII();

    string choice;

    while (!gameOver)
    {
        displayGameMenu();

        if (!getline(cin, choice))
        {
            return;
        }
choice = normalizeInput(choice);
        if (choice == "1")
        {
            playRound();
        }
        else if (choice == "2")
        {
            board.displayASCII();
        }
        else if (choice == "3")
        {
            displayPlayerInformation();
        }
        else if (choice == "4")
        {
            displayPropertyOwnership();
        }
        else if (choice == "5")
{
    saveGame();
}
        else if (choice == "6")
        {
            cout << "Returning to Main Menu.\n";
            return;
        }
        else if (choice == "7")
{
    humanTrade();
}
        else
        {
            cout << "Invalid choice. Please enter 1-7.\n";
        }
    }

    cout << "\n========== GAME OVER ==========\n";

    displayPlayerInformation();
}


void Game::handleTax(Player& player, int amount)
{
    cout << player.getName()
         << " must pay $" << amount
         << " to the bank.\n";

    if (player.deductMoney(amount))
    {
        cout << "Payment successful.\n";
    }
    else
    {
        cout << "Unable to make payment.\n";

        declareBankruptcy(player);
    }
}

void Game::sendToJail(Player& player)
{
    board.setPlayerPosition(player.getId(), 5);

    board.setJailStatus(player.getId(), true);

    cout << player.getName()
         << " has been sent to Jail!\n";

    cout << "The next turn will be skipped.\n";
}

void Game::handleChance(Player& player)
{
    std::uniform_int_distribution<int> distribution(1, 6);

    int event = distribution(chanceGenerator);

    cout << "\n--- CHANCE CARD ---\n";

    switch (event)
    {
        case 1:
            cout << "Bank dividend! Receive $100.\n";
            player.addMoney(100);
            break;

        case 2:
            cout << "Medical expenses! Pay $50.\n";
            handleTax(player, 50);
            break;

        case 3:
            cout << "You won a competition! Receive $150.\n";
            player.addMoney(150);
            break;

        case 4:
            cout << "Property maintenance! Pay $100.\n";
            handleTax(player, 100);
            break;

        case 5:
            cout << "Advance to GO! Receive $200.\n";
            board.setPlayerPosition(player.getId(), 0);
            player.addMoney(200);
            break;

        case 6:
            cout << "Go directly to Jail!\n";
            sendToJail(player);
            break;
    }
}

void Game::handleSpace(Player& player)
{
    int position = board.getPlayerPosition(player.getId());

    const BoardSpace& space = board.getSpace(position);

    switch (space.type)
    {
        case SpaceType::PROPERTY:
            handleProperty(player);
            break;

        case SpaceType::CHANCE:
            handleChance(player);
            break;

        case SpaceType::TAX:
            if (space.name == "Income Tax")
            {
                handleTax(player, 200);
            }
            else
            {
                handleTax(player, 100);
            }
            break;

        case SpaceType::JAIL:
            cout << "Just visiting Jail.\n";
            break;

        case SpaceType::GO_TO_JAIL:
            sendToJail(player);
            break;

        case SpaceType::FREE_PARKING:
            cout << "Free Parking! Enjoy your break.\n";
            break;

        case SpaceType::GO:
            cout << "You landed on GO!\n";
            break;
    }
}


void Game::displayGameMenu() const
{
    cout << "\n========== GAME MENU ==========\n";

    cout << "Current Round: " << roundNumber << endl;

    cout << "1. Play Next Round\n";
    cout << "2. Display Board\n";
    cout << "3. View Player Information\n";
    cout << "4. View Property Ownership\n";
    cout << "5. Save Game\n";
    cout << "6. Return to Main Menu\n";
    cout << "7. Trade with AI\n";

    cout << "\nEnter your choice: ";
}


void Game::displayPlayerInformation() const
{
    cout << "\n--- Human Player ---\n";

    human.displayInfo();

    cout << "Position: "
         << board.getSpace(
                board.getPlayerPosition(human.getId())
            ).name << endl;

    cout << "In Jail: "
         << (board.isInJail(human.getId()) ? "Yes" : "No")
         << endl;

    cout << "\n--- Computer Player ---\n";

    computer.displayInfo();
    cout << "Personality: "
     << ai.getPersonalityName() << endl;

    cout << "Position: "
         << board.getSpace(
                board.getPlayerPosition(computer.getId())
            ).name << endl;

    cout << "In Jail: "
         << (board.isInJail(computer.getId()) ? "Yes" : "No")
         << endl;
}

void Game::displayPropertyOwnership() const
{
    cout << "\n--- PROPERTY OWNERSHIP ---\n";

    for (int i = 0; i < board.getBoardSize(); i++)
    {
        const BoardSpace& space = board.getSpace(i);

        if (space.type == SpaceType::PROPERTY)
        {
            int ownerId = board.getPropertyOwner(i);

            string ownerName;

            if (ownerId == 0)
            {
                ownerName = "Bank";
            }
            else if (ownerId == human.getId())
            {
                ownerName = human.getName();
            }
            else
            {
                ownerName = computer.getName();
            }

            cout << space.name
                 << " | Owner: " << ownerName
                 << " | Price: $" << space.price
                 << " | Rent: $" << space.rent
                 << endl;
        }
    }
}


void Game::playRound()
{
    cout << "\n================================\n";

    cout << "           ROUND "
         << roundNumber << endl;

    cout << "================================\n";

    takeTurn(human);

    if (!gameOver)
    {
        takeTurn(computer);
    }

    // AI considers trading every five rounds.
    if (!gameOver && roundNumber % 5 == 0)
    {
        offerAITrade();
    }

    board.displayASCII();

    roundNumber++;
}


bool Game::transferProperty(
    Player& seller,
    Player& buyer,
    int position,
    int amount)
{
    if (position < 0 ||
        position >= board.getBoardSize())
    {
        return false;
    }

    if (seller.getId() == buyer.getId())
    {
        return false;
    }

    if (board.getPropertyOwner(position) != seller.getId())
    {
        cout << "Invalid property ownership.\n";
        return false;
    }

    if (amount <= 0 || !buyer.canAfford(amount))
    {
        cout << "Invalid price or insufficient funds.\n";
        return false;
    }

    if (!board.setPropertyOwner(position, buyer.getId()))
    {
        return false;
    }

    buyer.deductMoney(amount);

    seller.addMoney(amount);

    cout << "\nTrade completed successfully!\n";

    cout << buyer.getName()
         << " purchased "
         << board.getSpace(position).name
         << " from "
         << seller.getName()
         << " for $" << amount << ".\n";

    return true;
}

bool Game::readPositiveInteger(int& value)
{
    string input;

    if (!getline(cin, input))
    {
        return false;
    }

    stringstream stream(input);

    char extra;

    if (!(stream >> value) ||
        value <= 0 ||
        (stream >> extra))
    {
        cout << "Invalid number.\n";
        return false;
    }

    return true;
}

void Game::offerAITrade()
{
    int selectedPosition = -1;

    double bestRatio = -1.0;

    for (int i = 0; i < board.getBoardSize(); i++)
    {
        if (board.getPropertyOwner(i) == human.getId())
        {
            const BoardSpace& property = board.getSpace(i);

            int offer = ai.calculatePurchaseOffer(property);

            if (computer.getMoney() - offer <
                ai.getMinimumCashReserve())
            {
                continue;
            }

            double ratio =
                static_cast<double>(property.rent) /
                property.price;

            if (ratio > bestRatio)
            {
                bestRatio = ratio;
                selectedPosition = i;
            }
        }
    }

    if (selectedPosition == -1)
    {
        return;
    }

    const BoardSpace& property =
        board.getSpace(selectedPosition);

    int offer = ai.calculatePurchaseOffer(property);

    cout << "\n========== AI TRADE OFFER ==========\n";

    cout << "AI Personality: "
         << ai.getPersonalityName() << endl;

    cout << "AI wants to purchase "
         << property.name << ".\n";

    cout << "Original property price: $"
         << property.price << endl;

    cout << "AI offer: $" << offer << endl;

    cout << "\n1. Accept offer\n";
    cout << "2. Reject offer\n";
    cout << "3. Make counteroffer\n";

    cout << "Enter your choice: ";

    string choice;

    if (!getline(cin, choice))
    {
        return;
    }
choice = normalizeInput(choice);
    if (choice == "1")
    {
        transferProperty(
            human, computer, selectedPosition, offer);
    }
    else if (choice == "2")
    {
        cout << "AI trade offer rejected.\n";
    }
    else if (choice == "3")
    {
        int counterOffer;

        cout << "Enter your requested price: $";

        if (!readPositiveInteger(counterOffer))
        {
            return;
        }

        int maximumOffer =
            ai.calculateMaximumOffer(property);

        if (counterOffer <= maximumOffer &&
            computer.getMoney() - counterOffer >=
            ai.getMinimumCashReserve())
        {
            cout << "AI accepts your counteroffer!\n";

            transferProperty(
                human,
                computer,
                selectedPosition,
                counterOffer);
        }
        else
        {
            cout << "AI rejects your counteroffer.\n";

            cout << "AI reasoning: Price is too high "
                 << "or cash reserve would be too low.\n";
        }
    }
    else
    {
        cout << "Invalid choice. Trade cancelled.\n";
    }
}

void Game::humanTrade()
{
    cout << "\n========== PROPERTY TRADING ==========\n";

    bool foundProperty = false;

    for (int i = 0; i < board.getBoardSize(); i++)
    {
        if (board.getPropertyOwner(i) == computer.getId())
        {
            const BoardSpace& property = board.getSpace(i);

            cout << i << ". " << property.name
                 << " | Original price: $"
                 << property.price
                 << " | Rent: $"
                 << property.rent << endl;

            foundProperty = true;
        }
    }

    if (!foundProperty)
    {
        cout << "AI does not own any properties yet.\n";
        return;
    }

    int position;

    cout << "\nEnter the property number: ";

    if (!readPositiveInteger(position))
    {
        return;
    }

    if (position >= board.getBoardSize() ||
        board.getPropertyOwner(position) != computer.getId())
    {
        cout << "Invalid property selection.\n";
        return;
    }

    const BoardSpace& property = board.getSpace(position);

    int offer;

    cout << "Enter your purchase offer: $";

    if (!readPositiveInteger(offer))
    {
        return;
    }

    if (!human.canAfford(offer))
    {
        cout << "You cannot afford this offer.\n";
        return;
    }

    int minimumPrice = ai.calculateSellingPrice(property);

    if (offer >= minimumPrice)
    {
        cout << "AI accepts your offer!\n";

        transferProperty(
            computer, human, position, offer);
    }
    else
    {
        cout << "AI rejects your initial offer.\n";

        cout << "AI counteroffer: $"
             << minimumPrice << endl;

        cout << "Accept counteroffer? (Y/N): ";

        string choice;

        if (!getline(cin, choice))
        {
            return;
        }
choice = normalizeInput(choice);
        if (choice == "Y" || choice == "y")
        {
            transferProperty(
                computer, human, position, minimumPrice);
        }
        else
        {
            cout << "Trade cancelled.\n";
        }
    }
}

bool Game::saveGame() const
{
    ofstream file("savegame.txt");

    if (!file)
    {
        cout << "Error: Unable to create save file.\n";
        return false;
    }

    // File format identifier
    file << "MONOPOLY_SAVE_V1\n";

    // Human player information
    file << quoted(human.getName()) << endl;
    file << human.getMoney() << endl;

    // Computer player information
    file << computer.getMoney() << endl;

    // AI personality
    file << static_cast<int>(
        ai.getPersonality()) << endl;

    // Current round
    file << roundNumber << endl;

    // Player positions
    file << board.getPlayerPosition(1) << endl;
    file << board.getPlayerPosition(2) << endl;

    // Jail status
    file << board.isInJail(1) << endl;
    file << board.isInJail(2) << endl;

    // Property ownership
    file << board.getBoardSize() << endl;

    for (int i = 0; i < board.getBoardSize(); i++)
    {
        file << board.getPropertyOwner(i) << endl;
    }

    file.close();

    if (!file)
    {
        cout << "Error: Game could not be saved.\n";
        return false;
    }

    cout << "\nGame saved successfully!\n";
    cout << "Save file: savegame.txt\n";

    return true;
}

bool Game::loadGame()
{
    ifstream file("savegame.txt");

    if (!file)
    {
        cout << "\nNo saved game found.\n";
        return false;
    }

    string header;
    string playerName;

    int humanMoney;
    int computerMoney;
    int personalityValue;
    int savedRound;

    int humanPosition;
    int computerPosition;

    int humanJail;
    int computerJail;

    int boardSize;

    getline(file, header);

    if (header != "MONOPOLY_SAVE_V1")
    {
        cout << "Invalid save file format.\n";
        return false;
    }

    if (!(file >> quoted(playerName)
               >> humanMoney
               >> computerMoney
               >> personalityValue
               >> savedRound
               >> humanPosition
               >> computerPosition
               >> humanJail
               >> computerJail
               >> boardSize))
    {
        cout << "Error: Corrupted save file.\n";
        return false;
    }

    // Validate saved information
    if (playerName.empty() ||
        humanMoney < 0 ||
        computerMoney < 0 ||
        personalityValue < 0 ||
        personalityValue > 1 ||
        savedRound < 1 ||
        humanPosition < 0 ||
        humanPosition >= board.getBoardSize() ||
        computerPosition < 0 ||
        computerPosition >= board.getBoardSize() ||
        humanJail < 0 ||
        humanJail > 1 ||
        computerJail < 0 ||
        computerJail > 1 ||
        boardSize != board.getBoardSize())
    {
        cout << "Error: Invalid saved game data.\n";
        return false;
    }

    vector<int> owners(boardSize);

    for (int i = 0; i < boardSize; i++)
    {
        if (!(file >> owners[i]))
        {
            cout << "Error: Missing property data.\n";
            return false;
        }

        if (board.getSpace(i).type == SpaceType::PROPERTY)
        {
            if (owners[i] < 0 || owners[i] > 2)
            {
                cout << "Invalid property owner.\n";
                return false;
            }
        }
        else if (owners[i] != -1)
        {
            cout << "Invalid board data.\n";
            return false;
        }
    }

    // Restore human player
    human = Player(1, playerName, false);
    human.setMoney(humanMoney);

    // Restore computer player
    computer = Player(2, "AI Player", true);
    computer.setMoney(computerMoney);

    // Restore AI personality
    ai.setPersonality(
        static_cast<AIPersonality>(personalityValue));

    // Restore round number
    roundNumber = savedRound;

    // Restore player positions
    board.setPlayerPosition(1, humanPosition);
    board.setPlayerPosition(2, computerPosition);

    // Restore jail status
    board.setJailStatus(1, humanJail == 1);
    board.setJailStatus(2, computerJail == 1);

    // Restore property ownership
    for (int i = 0; i < boardSize; i++)
    {
        if (board.getSpace(i).type == SpaceType::PROPERTY)
        {
            board.setPropertyOwner(i, owners[i]);
        }
    }

    gameOver = false;

    cout << "\nGame loaded successfully!\n";
    cout << "Welcome back, " << human.getName() << "!\n";
    cout << "Resuming from Round " << roundNumber << ".\n";

    return true;
}
