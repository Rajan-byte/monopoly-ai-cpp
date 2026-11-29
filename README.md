
# Monopoly AI — C++ Console Game

![Language](https://img.shields.io/badge/Language-C%2B%2B17-blue)
![AI](https://img.shields.io/badge/AI-Rule--Based-purple)
![Tests](https://img.shields.io/badge/Tests-Passing-brightgreen)
![Platform](https://img.shields.io/badge/Platform-Console-orange)

## Overview

Monopoly AI is a console-based Monopoly game developed using C++17, where a human player competes against an intelligent, rule-based computer opponent.

The project combines object-oriented programming, personality-driven AI, strategic decision-making, property negotiation, and persistent game-state management.

## Key Features

- Interactive 20-space ASCII Monopoly board
- Human versus AI gameplay
- Random dice rolling and player movement
- Property purchasing and rent collection
- Chance cards, taxes, jail, and free parking
- Two distinct AI personalities
- AI-initiated property trading
- Human-initiated trading and counteroffers
- Explainable AI purchasing decisions
- Save and load functionality
- Bankruptcy detection and winner declaration
- Input validation and automated testing


## Gameplay Screenshots

### Main Menu
![Main Menu](screenshots/main-menu.png)

### ASCII Game Board
![Game Board](screenshots/game-board.png)

### AI Personality Selection
![AI Personality](screenshots/ai-personality.png)

### Explainable AI Decision-Making
The AI evaluates financial risk, property value, and available cash before making purchasing decisions.

![AI Decision](screenshots/ai-decision.png)

### AI Trading and Negotiation
Players can exchange trade offers and negotiate property prices with the AI opponent.

![AI Trading](screenshots/ai-trading.png)

### Automated Test Results
![Test Results](screenshots/test-results.png)


## AI Decision-Making

The AI evaluates property prices, potential rental income, available cash, existing properties, and financial risk.

| Feature | Aggressive AI | Conservative AI |
|---|---|---|
| Strategy | Property acquisition | Financial stability |
| Target cash reserve | $150 | $500 |
| Initial purchase offer | 110% of property price | 90% of property price |
| Maximum purchase offer | 140% | 110% |
| Minimum selling price | 140% | 120% |
| Risk tolerance | Higher | Lower |

The AI can initiate eligible trade offers every five rounds, evaluate human offers, and accept or reject counteroffers.

This implementation uses rule-based AI rather than machine learning or external AI APIs.

## Technologies Used

- C++17
- Object-Oriented Programming
- Standard Template Library (STL)
- Vectors and Maps
- File Input/Output
- Random Number Generation
- Assertion-Based Testing
- Visual Studio Code
- GCC / MinGW-w64

## Project Architecture

| Component | Responsibility |
|---|---|
| main.cpp | Main menu and game initialization |
| Player | Player information and financial operations |
| BoardSpace | Board space definitions |
| Board | Board state, positions, ownership, and jail status |
| Dice | Random dice generation |
| Game | Gameplay, rules, trading, and persistence |
| AIPlayer | AI personalities and decision-making |
| InputUtils | Input normalization and validation |
| Tests.cpp | Automated function tests |

## Build and Run

### Prerequisites

- C++17-compatible compiler
- GCC or an equivalent compiler
- Terminal or command prompt

### Compile

```bash
g++ -std=c++17 -Wall -Wextra -Wpedantic main.cpp Player.cpp Board.cpp Dice.cpp Game.cpp AIPlayer.cpp -o monopoly.exe
```

### Run on Windows

```powershell
.\monopoly.exe
```

## How to Play

1. Start a new game.
2. Enter your name.
3. Select an AI personality.
4. Roll the dice and move around the board.
5. Purchase properties and collect rent.
6. Negotiate property trades with the AI.
7. Save your progress whenever needed.
8. Win by bankrupting your opponent.

## Automated Testing

Compile the test program separately:

```bash
g++ -std=c++17 -Wall -Wextra -Wpedantic Tests.cpp Player.cpp Board.cpp Dice.cpp AIPlayer.cpp -o tests.exe
```

Run the tests:

```powershell
.\tests.exe
```

### Test Results

| Test Suite | Status |
|---|---|
| Player | Passed |
| Board | Passed |
| Dice | Passed |
| AIPlayer | Passed |
| InputUtils | Passed |

Manual testing also verified property trading, save/load functionality, corrupted save handling, jail persistence, input validation, and both victory conditions.

## Limitations

- Simplified 20-space board
- One human and one AI-controlled player
- No houses, hotels, mortgages, or auctions
- Single save-game slot
- Console-based interface
- Random generator state is not preserved in saved games

## Future Improvements

- Additional AI personalities
- Adaptive AI strategies
- Multiplayer support
- More advanced property valuation
- Game statistics and analytics
- Graphical user interface

## Development

Developed as an academic C++ programming project at Youngstown State University, with AI-assisted development and debugging.

## Disclaimer

This is an educational project inspired by Monopoly. It is not affiliated with or endorsed by Hasbro.
