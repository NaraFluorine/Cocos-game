#ifndef __CARD_TYPES_H__
#define __CARD_TYPES_H__

#include <string>
#include <vector>

namespace carddemo
{

enum class CardSuit
{
    Club,
    Diamond,
    Heart,
    Spade
};

enum class CardZone
{
    Tableau,
    Reserve,
    Waste,
    Consumed
};

enum class ActionType
{
    ReserveToWaste,
    TableauToWaste,
    ReserveBonus
};

enum class SpecialCardType
{
    None,
    Any,
    RedoPlus3
};

struct CardData
{
    std::string id;
    CardSuit suit;
    int rank;
    CardZone zone;
    SpecialCardType specialType;
    std::string homeSlotId;
    std::string currentSlotId;
    bool faceUp;
    std::vector<std::string> blockers;
};

struct MoveRecord
{
    ActionType type;
    std::string movedCardId;
    CardZone fromZone;
    std::string fromSlotId;
    std::string animationTargetSlotId;
    std::vector<std::string> flippedCardIds;
    int scoreBefore;
    int redoCountBefore;
    bool previousActionWasTableauMatchBefore;
};

class CardRule
{
public:
    static bool canMatch(int topRank, int candidateRank);
    static bool canMatch(const CardData& topCard, const CardData& candidateCard);
    static bool isRed(CardSuit suit);
    static std::string rankToString(int rank);
    static std::string suitToText(CardSuit suit);
    static std::string cardToText(const CardData& card);
    static std::string specialCardToText(SpecialCardType specialType);
    static std::string numberTextureKey(int rank);
    static std::string suitTextureKey(CardSuit suit);
};

} // namespace carddemo

#endif // __CARD_TYPES_H__
