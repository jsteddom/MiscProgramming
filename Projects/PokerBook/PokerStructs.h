#ifndef POKERSTRUCTS_H
#define POKERSTRUCTS_H
#include <iostream>
#include <vector>
#include <random>
#include <algorithm>
#include <string_view>
#include <ranges>   

const int flushCount {5};
enum Suit { Hearts = 0, Spades, Clubs, Diamonds, };
enum Rank { TWO = 2, THREE, FOUR, FIVE, SIX, SEVEN, EIGHT, NINE, TEN, JACK, QUEEN, KING, ACE, };
enum Hierarchy { HIGH_CARD, PAIR, TWO_PAIR, THREE_OF_A_KIND, STRAIGHT, FLUSH, FULL_HOUSE, FOUR_OF_A_KIND, STRAIGHT_FLUSH, ROYAL_FLUSH,};

struct Card {
    Rank cardRank;
    Suit cardSuit;
};
struct HandData {
    std::array<short, 13> rankCount{};  
    std::array<short, 4>  suitCount{};
    void add(short card) {
        ++rankCount[card % 13];
        ++suitCount[card / 13];
    }
};

struct Hand {
    std::pair<short, short> m_hand;
    Hierarchy highestHand {HIGH_CARD};
    std::array<short, 5> tieBreakers{};
    
};

struct EvaluatedHand {
    Hierarchy hierarchy{HIGH_CARD};
    std::array<short, 5> tieBreakers{};
};

constexpr std::string_view getCardSuit(const Card& userCard);
constexpr std::string_view getCardRank(const Card& userCard);
constexpr std::string_view getHandRank(const Hand& playerHand);
std::ostream& operator<<(std::ostream& out, const Card& userCard);
constexpr int deckCount {52};
constexpr std::array<Card, deckCount> deckOfCards {
    Card {TWO, Hearts}, Card {THREE, Hearts}, Card {FOUR, Hearts}, Card {FIVE, Hearts}, Card {SIX, Hearts}, Card {SEVEN, Hearts}, Card {EIGHT, Hearts},Card {NINE, Hearts},Card {TEN, Hearts},Card {JACK, Hearts},Card {QUEEN, Hearts},Card {KING, Hearts}, Card {ACE, Hearts},
    Card {TWO, Spades}, Card {THREE, Spades}, Card {FOUR, Spades}, Card {FIVE, Spades}, Card {SIX, Spades}, Card {SEVEN, Spades}, Card {EIGHT, Spades},Card {NINE, Spades},Card {TEN, Spades},Card {JACK, Spades},Card {QUEEN, Spades},Card {KING, Spades}, Card {ACE, Spades},
    Card {TWO, Clubs}, Card {THREE, Clubs}, Card {FOUR, Clubs}, Card {FIVE, Clubs}, Card {SIX, Clubs}, Card {SEVEN, Clubs}, Card {EIGHT, Clubs},Card {NINE, Clubs},Card {TEN, Clubs},Card {JACK, Clubs},Card {QUEEN, Clubs},Card {KING, Clubs}, Card {ACE, Clubs},
    Card {TWO, Diamonds}, Card {THREE, Diamonds}, Card {FOUR, Diamonds}, Card {FIVE, Diamonds}, Card {SIX, Diamonds}, Card {SEVEN, Diamonds}, Card {EIGHT, Diamonds},Card {NINE, Diamonds},Card {TEN, Diamonds},Card {JACK, Diamonds},Card {QUEEN, Diamonds},Card {KING, Diamonds}, Card {ACE, Diamonds}
};
class Deck {
private:
    std::vector<int> cards;
    std::size_t deckPtr { 0 };
    std::mt19937 gen{std::random_device{}()};
public:
    Deck() : cards(52) {
        std::cout << "\n---Constructing Deck---\n";
        std::iota(cards.begin(), cards.end(), 0);
        shuffle();
    }
    void shuffle() {
        std::shuffle(cards.begin(), cards.end(), gen);
        deckPtr = 0;
    }
    short draw() {
        if (deckPtr >= cards.size()) { return -1; }
        return cards[deckPtr++];
    }

};

class PokerTable {
private:
    Deck pokerDeck;
    std::vector<Hand> playerHands {};
    std::vector<short> communityCards {};
    //int tableCardPtr { 0 };
    int playerCount { 0 };
public:
    PokerTable() {
        playerHands.reserve(8);
        communityCards.reserve(5);
    }
    void newRound() {
        clearTable();
        shuffleDeck();
        generateHands();
    }
    void setPlayerCount(int count) {
        if (count <= 0 || count > 8) {
            std::cout << "Invalid Player Count!\n";
            return;
        }
        playerCount = count;
    }
    void shuffleDeck() {
        pokerDeck.shuffle();
    }
    void clearTable() {
        playerHands.clear();
        communityCards.clear();
    }
    void generateHands() {
        for (auto i { 0 }; i < playerCount; i++) {
            playerHands.push_back(Hand {{pokerDeck.draw(), pokerDeck.draw()}});
        } 
    }
    void printCommunityCards() {
        for (const auto& card : communityCards) {
            std::cout << deckOfCards[card];
        }
    }
    void printPlayerHands() {
        std::cout << "Player hands\n";
        for (const auto& hand : playerHands) {
            std::cout << "Player:\n";
            std::cout << deckOfCards[hand.m_hand.first] << deckOfCards[hand.m_hand.second] << "\n";
            std::cout << "Hand Rank: " << getHandRank(hand) << "\n";
        }
    }
    void drawCard() {
        communityCards.push_back(pokerDeck.draw());
    }
    void checkOdds();
    std::vector<short> cardHelper(const Hand& playerHand);
    //std::vector<Card>& getTableRef() { return communityCards; }


};

#endif