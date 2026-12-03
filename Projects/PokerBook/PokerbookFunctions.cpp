#include "PokerStructs.h"
constexpr std::string_view getCardRank(const Card& userCard) {
    switch(userCard.cardRank) {
        case TWO: return "TWO";
        case THREE: return "THREE";
        case FOUR: return "FOUR";
        case FIVE: return "FIVE";
        case SIX: return "SIX";
        case SEVEN: return "SEVEN";
        case EIGHT: return "EIGHT";
        case NINE: return "NINE";
        case TEN: return "TEN";
        case JACK: return "JACK";
        case QUEEN: return "QUEEN";
        case KING: return "KING";
        case ACE: return "ACE";
        default: return "???";
    }
}
constexpr std::string_view getCardSuit(const Card& userCard) {
    switch(userCard.cardSuit) {
        case Hearts: return "Hearts";
        case Spades: return "Spades";
        case Clubs: return "Clubs";
        case Diamonds: return "Diamonds";
        default: return "???";
    }
}
constexpr std::string_view getHandRank(const Hand& playerHand) {
    switch (playerHand.highestHand) {
    case HIGH_CARD: return "HIGH_CARD";
    case PAIR: return "PAIR";
    case TWO_PAIR: return "TWO_PAIR";
    case THREE_OF_A_KIND: return "THREE_OF_A_KIND";
    case STRAIGHT: return "STRAIGHT";
    case FLUSH: return "FLUSH";
    case FULL_HOUSE: return "FULL_HOUSE";
    case FOUR_OF_A_KIND: return "FOUR_OF_A_KIND";
    case STRAIGHT_FLUSH: return "STRAIGHT_FLUSH";
    case ROYAL_FLUSH: return "ROYAL_FLUSH";
    default:
        return "???";
        break;
    }
}


std::ostream& operator<<(std::ostream& out, const Card& userCard) {
    out << "Rank: " <<getCardRank(userCard) << " Suit: " << getCardSuit(userCard) << "\n";
    return out;
}

EvaluatedHand evaluateFiveCardHand(const std::array<short, 5>& cards) {

    std::array<short, 13> rankCount{};
    std::array<short, 4> suitCount{};

    for (short card : cards) {
        ++rankCount[card % 13];
        ++suitCount[card / 13];
    }

    // Determine flush
    bool flush = std::ranges::any_of(
        suitCount, [](short count) { return count == 5; }
    );

    // Determine rank presence
    std::array<bool, 13> present{};

    for (size_t i = 0; i < 13; ++i)
        present[i] = rankCount[i] != 0;

    // Determine straight and its highest rank
    short straightHigh = -1;

    for (int i = 12; i >= 4; --i) {
        bool straight = true;

        for (int j = 0; j < 5; ++j) {
            if (!present[i - j]) {
                straight = false;
                break;
            }
        }

        if (straight) {
            straightHigh = i;
            break;
        }
    }

    // Ace-low straight: A, 2, 3, 4, 5
    if (straightHigh == -1 &&
        present[12] && present[0] &&
        present[1] && present[2] && present[3]) {
        straightHigh = 3;
    }

    // Group ranks by frequency
    std::vector<std::pair<short, short>> groups;

    for (int i = 12; i >= 0; --i) {
        if (rankCount[i] > 0)
            groups.push_back({rankCount[i], i});
    }

    // Sort by frequency, then rank
    std::sort(groups.begin(), groups.end(),
        [](const auto& a, const auto& b) {
            if (a.first != b.first)
                return a.first > b.first;
            return a.second > b.second;
        });

    EvaluatedHand result;

    // Straight flush
    if (flush && straightHigh != -1) {
        result.hierarchy = STRAIGHT_FLUSH;
        result.tieBreakers[0] = straightHigh;
    }

    // Four of a kind
    else if (groups[0].first == 4) {
        result.hierarchy = FOUR_OF_A_KIND;
        result.tieBreakers[0] = groups[0].second;
        result.tieBreakers[1] = groups[1].second;
    }

    // Full house
    else if (groups[0].first == 3 && groups[1].first == 2) {
        result.hierarchy = FULL_HOUSE;
        result.tieBreakers[0] = groups[0].second;
        result.tieBreakers[1] = groups[1].second;
    }

    // Flush
    else if (flush) {
        result.hierarchy = FLUSH;

        size_t index = 0;
        for (int i = 12; i >= 0; --i) {
            if (rankCount[i] > 0)
                result.tieBreakers[index++] = i;
        }
    }

    // Straight
    else if (straightHigh != -1) {
        result.hierarchy = STRAIGHT;
        result.tieBreakers[0] = straightHigh;
    }

    // Three of a kind
    else if (groups[0].first == 3) {
        result.hierarchy = THREE_OF_A_KIND;
        result.tieBreakers[0] = groups[0].second;

        size_t index = 1;
        for (size_t i = 1; i < groups.size(); ++i)
            result.tieBreakers[index++] = groups[i].second;
    }

    // Two pair
    else if (groups[0].first == 2 && groups[1].first == 2) {
        result.hierarchy = TWO_PAIR;
        result.tieBreakers[0] = groups[0].second;
        result.tieBreakers[1] = groups[1].second;
        result.tieBreakers[2] = groups[2].second;
    }

    // One pair
    else if (groups[0].first == 2) {
        result.hierarchy = PAIR;
        result.tieBreakers[0] = groups[0].second;

        size_t index = 1;
        for (size_t i = 1; i < groups.size(); ++i)
            result.tieBreakers[index++] = groups[i].second;
    }

    // High card
    else {
        result.hierarchy = HIGH_CARD;

        for (size_t i = 0; i < groups.size(); ++i)
            result.tieBreakers[i] = groups[i].second;
    }

    return result;
}


void evaluateBestHand(const std::vector<short>& cards, Hand& playerHand) {

    if (cards.size() < 5 || cards.size() > 7)
        return;

    auto considerHand = [&](const std::array<short, 5>& candidate) {

        EvaluatedHand evaluated = evaluateFiveCardHand(candidate);

        if (evaluated.hierarchy > playerHand.highestHand ||
            (evaluated.hierarchy == playerHand.highestHand &&
             evaluated.tieBreakers > playerHand.tieBreakers)) {

            playerHand.highestHand = evaluated.hierarchy;
            playerHand.tieBreakers = evaluated.tieBreakers;
        }
    };

    // Exactly five cards
    if (cards.size() == 5) {
        std::array<short, 5> candidate{};
        std::copy(cards.begin(), cards.end(), candidate.begin());
        considerHand(candidate);
    }

    // Six cards: exclude one
    else if (cards.size() == 6) {
        for (size_t i = 0; i < 6; ++i) {
            std::array<short, 5> candidate{};
            size_t index = 0;

            for (size_t j = 0; j < 6; ++j) {
                if (j != i)
                    candidate[index++] = cards[j];
            }

            considerHand(candidate);
        }
    }

    // Seven cards: exclude two
    else {
        for (size_t i = 0; i < 6; ++i) {
            for (size_t j = i + 1; j < 7; ++j) {

                std::array<short, 5> candidate{};
                size_t index = 0;

                for (size_t k = 0; k < 7; ++k) {
                    if (k == i || k == j)
                        continue;

                    candidate[index++] = cards[k];
                }

                considerHand(candidate);
            }
        }
    }
}



void PokerTable::checkOdds() {
    
}
std::vector<short> PokerTable::cardHelper(const Hand& playerHand) {
    std::vector<short> cards;
    cards.reserve(7);
    cards.push_back(playerHand.m_hand.first);
    cards.push_back(playerHand.m_hand.second);
    for (const auto& card : communityCards) {
        cards.push_back(card);
    }
    std::sort(cards.begin(), cards.end());
    return cards;
}

/*

void printCard(const Card& pokerCard) {
    std::cout << "  - - - - - - ";
    std::cout << " |"<< getCardRank(pokerCard) << "     |";
    std::cout << " |           |";
    std::cout << " |           |";
    std::cout << " |           |";
    std::cout << " |"<< getCardSuit(pokerCard) << "     |";
    std::cout << "  - - - - - - ";

}

*/