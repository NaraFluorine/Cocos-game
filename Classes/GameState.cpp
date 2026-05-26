#include "GameState.h"

#include <cmath>

namespace carddemo
{

namespace
{
    const char* const kWasteSlotId = "waste";
}

bool CardRule::canMatch(int topRank, int candidateRank)
{
    return std::abs(topRank - candidateRank) == 1;
}

bool CardRule::canMatch(const CardData& topCard, const CardData& candidateCard)
{
    if (topCard.specialType == SpecialCardType::Any || candidateCard.specialType == SpecialCardType::Any)
    {
        return true;
    }

    if (topCard.specialType != SpecialCardType::None || candidateCard.specialType != SpecialCardType::None)
    {
        return false;
    }

    return canMatch(topCard.rank, candidateCard.rank);
}

bool CardRule::isRed(CardSuit suit)
{
    return suit == CardSuit::Diamond || suit == CardSuit::Heart;
}

std::string CardRule::rankToString(int rank)
{
    switch (rank)
    {
    case 1:
        return "A";
    case 11:
        return "J";
    case 12:
        return "Q";
    case 13:
        return "K";
    default:
        return std::to_string(rank);
    }
}

std::string CardRule::suitToText(CardSuit suit)
{
    switch (suit)
    {
    case CardSuit::Club:
        return "Club";
    case CardSuit::Diamond:
        return "Diamond";
    case CardSuit::Heart:
        return "Heart";
    case CardSuit::Spade:
        return "Spade";
    }

    return "Unknown";
}

std::string CardRule::cardToText(const CardData& card)
{
    if (card.specialType != SpecialCardType::None)
    {
        return specialCardToText(card.specialType);
    }

    return suitToText(card.suit) + " " + rankToString(card.rank);
}

std::string CardRule::specialCardToText(SpecialCardType specialType)
{
    switch (specialType)
    {
    case SpecialCardType::Any:
        return "Any";
    case SpecialCardType::RedoPlus3:
        return "+3";
    case SpecialCardType::None:
    default:
        return "";
    }
}

std::string CardRule::numberTextureKey(int rank)
{
    return rankToString(rank);
}

std::string CardRule::suitTextureKey(CardSuit suit)
{
    switch (suit)
    {
    case CardSuit::Club:
        return "club";
    case CardSuit::Diamond:
        return "diamond";
    case CardSuit::Heart:
        return "heart";
    case CardSuit::Spade:
        return "spade";
    }

    return "club";
}

GameState::GameState()
{
    reset();
}

void GameState::reset()
{
    _cards.clear();
    _allCardOrder.clear();
    _tableauOrder.clear();
    _reserveOrder.clear();
    _wasteStack.clear();
    _history.clear();
    _score = 0;
    _redoCount = 100;
    _previousActionWasTableauMatch = false;

    addCard("waste_spade_4", CardSuit::Spade, 4, CardZone::Waste, SpecialCardType::None, kWasteSlotId, true, std::vector<std::string>());
    _wasteStack.push_back("waste_spade_4");

    addCard("reserve_heart_3", CardSuit::Heart, 3, CardZone::Reserve, SpecialCardType::None, "reserve_1", true, std::vector<std::string>());
    addCard("reserve_club_a", CardSuit::Club, 1, CardZone::Reserve, SpecialCardType::None, "reserve_2", true, std::vector<std::string>());

    _reserveOrder.push_back("reserve_heart_3");
    _reserveOrder.push_back("reserve_club_a");

    addCard("table_top_left_k", CardSuit::Diamond, 13, CardZone::Tableau, SpecialCardType::None, "table_top_left", true,
            std::vector<std::string>(1, "table_mid_left_3"));
    addCard("table_top_right_3", CardSuit::Heart, 3, CardZone::Tableau, SpecialCardType::None, "table_top_right", true,
            std::vector<std::string>(1, "table_mid_right_3"));
    addCard("table_mid_left_3", CardSuit::Club, 3, CardZone::Tableau, SpecialCardType::None, "table_mid_left", true,
            std::vector<std::string>(1, "table_bottom_left_3"));
    addCard("table_mid_right_3", CardSuit::Spade, 3, CardZone::Tableau, SpecialCardType::None, "table_mid_right", true,
            std::vector<std::string>(1, "table_bottom_right_2"));
    addCard("table_bottom_left_3", CardSuit::Diamond, 3, CardZone::Tableau, SpecialCardType::None, "table_bottom_left", true, std::vector<std::string>());
    addCard("table_bottom_right_2", CardSuit::Heart, 2, CardZone::Tableau, SpecialCardType::None, "table_bottom_right", true, std::vector<std::string>());

    _tableauOrder.push_back("table_top_left_k");
    _tableauOrder.push_back("table_top_right_3");
    _tableauOrder.push_back("table_mid_left_3");
    _tableauOrder.push_back("table_mid_right_3");
    _tableauOrder.push_back("table_bottom_left_3");
    _tableauOrder.push_back("table_bottom_right_2");
}

const CardData* GameState::getCard(const std::string& cardId) const
{
    return findCard(cardId);
}

const CardData* GameState::getWasteTopCard() const
{
    if (_wasteStack.empty())
    {
        return nullptr;
    }

    return findCard(_wasteStack.back());
}

const CardData* GameState::getReserveTopCard() const
{
    return findTopReserveCard();
}

const std::vector<std::string>& GameState::getAllCardOrder() const
{
    return _allCardOrder;
}

const std::vector<std::string>& GameState::getTableauCardOrder() const
{
    return _tableauOrder;
}

const std::vector<std::string>& GameState::getReserveCardOrder() const
{
    return _reserveOrder;
}

const std::vector<std::string>& GameState::getWasteStack() const
{
    return _wasteStack;
}

bool GameState::tryUseReserveCard(const std::string& cardId, MoveRecord& outRecord, std::string& outReason)
{
    const CardData* card = findCard(cardId);
    const CardData* topReserveCard = findTopReserveCard();
    if (card != nullptr && topReserveCard != nullptr && topReserveCard->id != cardId)
    {
        outReason = "Please use the front stack card first.";
        return false;
    }

    if (card != nullptr && card->specialType == SpecialCardType::RedoPlus3)
    {
        return useReserveBonusCard(cardId, outRecord, outReason);
    }

    return moveCardToWaste(cardId, ActionType::ReserveToWaste, outRecord, outReason, false);
}

bool GameState::tryPlayTableauCard(const std::string& cardId, MoveRecord& outRecord, std::string& outReason)
{
    return moveCardToWaste(cardId, ActionType::TableauToWaste, outRecord, outReason, true);
}

bool GameState::undo(MoveRecord& outRecord)
{
    if (_history.empty())
    {
        return false;
    }

    outRecord = _history.back();
    _history.pop_back();

    if (outRecord.type != ActionType::ReserveBonus)
    {
        if (_wasteStack.empty() || _wasteStack.back() != outRecord.movedCardId)
        {
            return false;
        }

        _wasteStack.pop_back();
    }

    CardData* movedCard = findCard(outRecord.movedCardId);
    if (movedCard == nullptr)
    {
        return false;
    }

    movedCard->zone = outRecord.fromZone;
    movedCard->currentSlotId = outRecord.fromSlotId;
    movedCard->faceUp = true;
    _score = outRecord.scoreBefore;
    _redoCount = outRecord.redoCountBefore;
    _previousActionWasTableauMatch = outRecord.previousActionWasTableauMatchBefore;

    for (size_t i = 0; i < outRecord.flippedCardIds.size(); ++i)
    {
        CardData* flippedCard = findCard(outRecord.flippedCardIds[i]);
        if (flippedCard != nullptr && flippedCard->zone == CardZone::Tableau)
        {
            flippedCard->faceUp = false;
        }
    }

    return true;
}

bool GameState::canUndo() const
{
    return !_history.empty();
}

bool GameState::isReserveCardPlayable(const std::string& cardId) const
{
    const CardData* card = findCard(cardId);
    const CardData* topReserveCard = findTopReserveCard();

    return card != nullptr
        && topReserveCard != nullptr
        && card->zone == CardZone::Reserve
        && card->faceUp
        && topReserveCard->id == cardId;
}

bool GameState::isTableauCardPlayable(const std::string& cardId) const
{
    const CardData* card = findCard(cardId);
    const CardData* topCard = getWasteTopCard();

    return card != nullptr
        && topCard != nullptr
        && card->zone == CardZone::Tableau
        && card->faceUp
        && !isCardBlocked(*card)
        && CardRule::canMatch(*topCard, *card);
}

int GameState::getRemainingTableauCount() const
{
    int count = 0;
    for (size_t i = 0; i < _tableauOrder.size(); ++i)
    {
        const CardData* card = findCard(_tableauOrder[i]);
        if (card != nullptr && card->zone == CardZone::Tableau)
        {
            ++count;
        }
    }
    return count;
}

int GameState::getRemainingReserveCount() const
{
    int count = 0;
    for (size_t i = 0; i < _reserveOrder.size(); ++i)
    {
        const CardData* card = findCard(_reserveOrder[i]);
        if (card != nullptr && card->zone == CardZone::Reserve)
        {
            ++count;
        }
    }
    return count;
}

int GameState::getHistoryCount() const
{
    return static_cast<int>(_history.size());
}

int GameState::getScore() const
{
    return _score;
}

int GameState::getRedoCount() const
{
    return _redoCount;
}

void GameState::addCard(const std::string& id,
                        CardSuit suit,
                        int rank,
                        CardZone zone,
                        SpecialCardType specialType,
                        const std::string& slotId,
                        bool faceUp,
                        const std::vector<std::string>& blockers)
{
    CardData card;
    card.id = id;
    card.suit = suit;
    card.rank = rank;
    card.zone = zone;
    card.specialType = specialType;
    card.homeSlotId = slotId;
    card.currentSlotId = slotId;
    card.faceUp = faceUp;
    card.blockers = blockers;

    _cards[id] = card;
    _allCardOrder.push_back(id);
}

CardData* GameState::findCard(const std::string& cardId)
{
    std::unordered_map<std::string, CardData>::iterator it = _cards.find(cardId);
    if (it == _cards.end())
    {
        return nullptr;
    }

    return &it->second;
}

const CardData* GameState::findCard(const std::string& cardId) const
{
    std::unordered_map<std::string, CardData>::const_iterator it = _cards.find(cardId);
    if (it == _cards.end())
    {
        return nullptr;
    }

    return &it->second;
}

const CardData* GameState::findTopReserveCard() const
{
    for (std::vector<std::string>::const_reverse_iterator it = _reserveOrder.rbegin(); it != _reserveOrder.rend(); ++it)
    {
        const CardData* card = findCard(*it);
        if (card != nullptr && card->zone == CardZone::Reserve && card->faceUp)
        {
            return card;
        }
    }

    return nullptr;
}

bool GameState::moveCardToWaste(const std::string& cardId,
                                ActionType actionType,
                                MoveRecord& outRecord,
                                std::string& outReason,
                                bool requireMatch)
{
    CardData* card = findCard(cardId);
    const CardData* topCard = getWasteTopCard();

    if (card == nullptr)
    {
        outReason = "Card not found.";
        return false;
    }

    if (card->zone == CardZone::Waste)
    {
        outReason = "The top card cannot be picked again.";
        return false;
    }

    if (card->zone == CardZone::Tableau)
    {
        if (!card->faceUp)
        {
            outReason = "This tableau card is still covered.";
            return false;
        }

        if (isCardBlocked(*card))
        {
            outReason = "Please clear the covering card first.";
            return false;
        }
    }

    if (card->zone == CardZone::Reserve && !card->faceUp)
    {
        outReason = "This reserve card is unavailable.";
        return false;
    }

    if (card->zone == CardZone::Reserve)
    {
        const CardData* topReserveCard = findTopReserveCard();
        if (topReserveCard == nullptr || topReserveCard->id != card->id)
        {
            outReason = "Please use the front stack card first.";
            return false;
        }
    }

    if (requireMatch)
    {
        if (topCard == nullptr)
        {
            outReason = "There is no top card to match.";
            return false;
        }

        if (!CardRule::canMatch(*topCard, *card))
        {
            outReason = topCard->specialType == SpecialCardType::None
                ? "Tableau card must differ by 1 from the top card."
                : "This tableau card cannot match the current special top card.";
            return false;
        }
    }

    outRecord.type = actionType;
    outRecord.movedCardId = card->id;
    outRecord.fromZone = card->zone;
    outRecord.fromSlotId = card->currentSlotId;
    outRecord.animationTargetSlotId = kWasteSlotId;
    outRecord.flippedCardIds.clear();
    outRecord.scoreBefore = _score;
    outRecord.redoCountBefore = _redoCount;
    outRecord.previousActionWasTableauMatchBefore = _previousActionWasTableauMatch;

    card->zone = CardZone::Waste;
    card->currentSlotId = kWasteSlotId;
    card->faceUp = true;

    _wasteStack.push_back(card->id);
    outRecord.flippedCardIds = revealNewlyAvailableTableauCards();
    _history.push_back(outRecord);

    // Score rule:
    // - tableau match: +2
    // - if the previous resolved action was also a tableau match: +1 extra
    // - stack replace scores 0 and breaks the chain
    // - undo only restores the previous scoring state
    if (actionType == ActionType::TableauToWaste)
    {
        _score += _previousActionWasTableauMatch ? 3 : 2;
        _previousActionWasTableauMatch = true;
    }
    else
    {
        _previousActionWasTableauMatch = false;
    }

    return true;
}

bool GameState::useReserveBonusCard(const std::string& cardId,
                                    MoveRecord& outRecord,
                                    std::string& outReason)
{
    CardData* card = findCard(cardId);
    if (card == nullptr)
    {
        outReason = "Card not found.";
        return false;
    }

    if (card->zone != CardZone::Reserve || !card->faceUp)
    {
        outReason = "This special card is unavailable.";
        return false;
    }

    outRecord.type = ActionType::ReserveBonus;
    outRecord.movedCardId = card->id;
    outRecord.fromZone = card->zone;
    outRecord.fromSlotId = card->currentSlotId;
    outRecord.animationTargetSlotId = kWasteSlotId;
    outRecord.flippedCardIds.clear();
    outRecord.scoreBefore = _score;
    outRecord.redoCountBefore = _redoCount;
    outRecord.previousActionWasTableauMatchBefore = _previousActionWasTableauMatch;

    card->zone = CardZone::Consumed;
    card->currentSlotId = "consumed";
    card->faceUp = true;

    if (card->specialType == SpecialCardType::RedoPlus3)
    {
        _redoCount += 3;
    }

    _previousActionWasTableauMatch = false;
    _history.push_back(outRecord);
    return true;
}

bool GameState::isCardBlocked(const CardData& card) const
{
    for (size_t i = 0; i < card.blockers.size(); ++i)
    {
        const CardData* blocker = findCard(card.blockers[i]);
        if (blocker != nullptr && blocker->zone != CardZone::Waste)
        {
            return true;
        }
    }

    return false;
}

std::vector<std::string> GameState::revealNewlyAvailableTableauCards()
{
    std::vector<std::string> flipped;

    for (size_t i = 0; i < _tableauOrder.size(); ++i)
    {
        CardData* card = findCard(_tableauOrder[i]);
        if (card != nullptr && card->zone == CardZone::Tableau && !card->faceUp && !isCardBlocked(*card))
        {
            card->faceUp = true;
            flipped.push_back(card->id);
        }
    }

    return flipped;
}

} // namespace carddemo
