#ifndef __GAME_STATE_H__
#define __GAME_STATE_H__

#include "CardTypes.h"

#include <string>
#include <unordered_map>
#include <vector>

namespace carddemo
{

class GameState
{
public:
    GameState();

    void reset();

    const CardData* getCard(const std::string& cardId) const;
    const CardData* getWasteTopCard() const;
    const CardData* getReserveTopCard() const;

    const std::vector<std::string>& getAllCardOrder() const;
    const std::vector<std::string>& getTableauCardOrder() const;
    const std::vector<std::string>& getReserveCardOrder() const;
    const std::vector<std::string>& getWasteStack() const;

    bool tryUseReserveCard(const std::string& cardId, MoveRecord& outRecord, std::string& outReason);
    bool tryPlayTableauCard(const std::string& cardId, MoveRecord& outRecord, std::string& outReason);
    bool undo(MoveRecord& outRecord);
    bool canUndo() const;

    bool isReserveCardPlayable(const std::string& cardId) const;
    bool isTableauCardPlayable(const std::string& cardId) const;

    int getRemainingTableauCount() const;
    int getRemainingReserveCount() const;
    int getHistoryCount() const;
    int getScore() const;
    int getRedoCount() const;

private:
    std::unordered_map<std::string, CardData> _cards;
    std::vector<std::string> _allCardOrder;
    std::vector<std::string> _tableauOrder;
    std::vector<std::string> _reserveOrder;
    std::vector<std::string> _wasteStack;
    std::vector<MoveRecord> _history;
    int _score;
    int _redoCount;
    bool _previousActionWasTableauMatch;

    void addCard(const std::string& id,
                 CardSuit suit,
                 int rank,
                 CardZone zone,
                 SpecialCardType specialType,
                 const std::string& slotId,
                 bool faceUp,
                 const std::vector<std::string>& blockers);

    CardData* findCard(const std::string& cardId);
    const CardData* findCard(const std::string& cardId) const;
    const CardData* findTopReserveCard() const;
    bool moveCardToWaste(const std::string& cardId,
                         ActionType actionType,
                         MoveRecord& outRecord,
                         std::string& outReason,
                         bool requireMatch);
    bool useReserveBonusCard(const std::string& cardId,
                             MoveRecord& outRecord,
                             std::string& outReason);
    bool isCardBlocked(const CardData& card) const;
    std::vector<std::string> revealNewlyAvailableTableauCards();
};

} // namespace carddemo

#endif // __GAME_STATE_H__
