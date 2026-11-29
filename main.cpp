
#include <iostream>
#include <string>
#include "Game.h"
#include "InputUtils.h"

using namespace std;

void displayMainMenu()
{
    cout << "\n================================\n";
    cout << "       C++ MONOPOLY GAME\n";
    cout << "================================\n";

    cout << "1. Start New Game\n";
    cout << "2. Load Saved Game\n";
    cout << "3. How to Play\n";
    cout << "4. Exit\n";

    cout << "\nEnter your choice: ";
}

void displayInstructions()
{
    cout << "\n========== HOW TO PLAY ==========\n";

    cout << "1. Both players start with $1500.\n";
    cout << "2. Roll two dice to move around the board.\n";
    cout << "3. Buy available properties.\n";
    cout << "4. Pay rent when landing on an opponent's property.\n";
    cout << "5. Receive $200 when passing or landing on GO.\n";
    cout << "6. Chance spaces generate random events.\n";
    cout << "7. Pay taxes when landing on tax spaces.\n";
    cout << "8. Players sent to Jail skip their next turn.\n";
    cout << "9. Free Parking has no penalty or reward.\n";
    cout << "10. Doubles do not grant an extra turn.\n";
    cout << "11. The last player remaining wins.\n";
    cout << "12. Trade properties and negotiate with the AI.\n";
    cout << "13. Save your game and resume it later.\n";

    cout << "\nPress Enter to return to Main Menu...";

    string input;
    getline(cin, input);
}

AIPersonality selectAIPersonality()
{
    string choice;

    while (true)
    {
        cout << "\n--- SELECT AI PERSONALITY ---\n";

        cout << "1. Aggressive AI\n";
        cout << "   Takes risks and buys more properties.\n";

        cout << "2. Conservative AI\n";
        cout << "   Protects cash and evaluates investments.\n";

        cout << "\nEnter your choice: ";

        if (!getline(cin, choice))
        {
            return AIPersonality::CONSERVATIVE;
        }
        choice = normalizeInput(choice);

        if (choice == "1")
        {
            return AIPersonality::AGGRESSIVE;
        }
        else if (choice == "2")
        {
            return AIPersonality::CONSERVATIVE;
        }
        else
        {
            cout << "Invalid choice. Enter 1 or 2.\n";
        }
    }
}

int main()
{
    string choice;

    while (true)
    {
        displayMainMenu();

        if (!getline(cin, choice))
        {
            break;
        }

        if (choice == "1")
        {
            string playerName;

            cout << "\nEnter your name: ";

            if (!getline(cin, playerName))
            {
                break;
            }
playerName = trimInput(playerName);
            if (playerName.empty())
            {
                playerName = "Human Player";
            }

            AIPersonality personality = selectAIPersonality();

            if (!cin)
            {
                break;
            }

            Game game(playerName, personality);

            game.start();
        }
        else if (choice == "2")
        {
            Game game("Player", AIPersonality::CONSERVATIVE);

            if (game.loadGame())
            {
                game.start();
            }
        }
        else if (choice == "3")
        {
            displayInstructions();
        }
        else if (choice == "4")
        {
            cout << "\nThank you for playing Monopoly!\n";
            break;
        }
        else
        {
            cout << "Invalid choice. Please enter 1-4.\n";
        }
    }

    return 0;
}
