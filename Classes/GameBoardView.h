#ifndef __GAME_BOARD_VIEW_H__
#define __GAME_BOARD_VIEW_H__

#include "CardNode.h"
#include "GameState.h"
#include "cocos2d.h"

#include <functional>
#include <unordered_map>

class GameBoardView : public cocos2d::Node
{
public:
    typedef std::function<void(const std::string&)> CardClickCallback;
    typedef std::function<void()> SimpleCallback;

    static GameBoardView* create(carddemo::GameState* gameState);

    bool init(carddemo::GameState* gameState);

    void setCardClickCallback(const CardClickCallback& callback);
    void setUndoCallback(const SimpleCallback& callback);
    void setResetCallback(const SimpleCallback& callback);

    void syncFromState();
    void animatePlay(const carddemo::MoveRecord& record, const std::function<void()>& onDone);
    void animateUndo(const carddemo::MoveRecord& record, const std::function<void()>& onDone);

    void setHintText(const std::string& text);
    void setInputEnabled(bool enabled);

private:
    carddemo::GameState* _gameState;
    std::unordered_map<std::string, CardNode*> _cardNodes;
    std::unordered_map<std::string, cocos2d::Vec2> _slotPositions;

    CardClickCallback _cardClickCallback;
    SimpleCallback _undoCallback;
    SimpleCallback _resetCallback;

    cocos2d::Label* _hintLabel;
    cocos2d::Label* _progressLabel;
    cocos2d::Label* _winLabel;
    bool _inputEnabled;

    void buildBoard();
    void buildButtons();
    void buildCards();
    void buildTouchHandler();

    void syncCardNode(const std::string& cardId, bool updatePosition);
    void syncWithoutMovingCard(const std::string& movingCardId);
    void updateProgressText();

    cocos2d::Vec2 getPositionForSlotId(const std::string& slotId) const;
    cocos2d::Vec2 getPositionForCard(const carddemo::CardData& card) const;
    int getZOrderForCard(const carddemo::CardData& card) const;
    bool isCardPlayable(const carddemo::CardData& card) const;
    std::string hitTestCard(const cocos2d::Vec2& worldPoint) const;
};

#endif // __GAME_BOARD_VIEW_H__
