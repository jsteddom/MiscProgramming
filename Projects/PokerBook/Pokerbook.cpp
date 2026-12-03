#include <iostream>
#include <vector>
#include <random>
#include <algorithm>
#include <string_view>
#include "PokerStructs.h"




void PokerGameMenu() {
    std::cout << "1. Simulate playthrough\n";
    std::cout << "2. Set player count\n";
    std::cout << "Your choice: ";
}






int main() {
    PokerTable gameTable;
    int choice { -1 };
    while (choice != 0) {
        PokerGameMenu();
        std::cin >> choice;
        switch (choice) {
            case 1:
                gameTable.newRound();
                gameTable.drawCard();
                gameTable.drawCard();
                gameTable.drawCard();
                gameTable.drawCard();
                gameTable.drawCard();
                gameTable.printCommunityCards();
                gameTable.printPlayerHands();
                gameTable.checkOdds();
                break;
            case 2:
                gameTable.setPlayerCount(4);
                break;
            default:
                break;
        }
    }
    return 0;
}