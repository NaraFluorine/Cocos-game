/****************************************************************************
 Copyright (c) 2017-2018 Xiamen Yaji Software Co., Ltd.
 
 http://www.cocos2d-x.org
 
 Permission is hereby granted, free of charge, to any person obtaining a copy
 of this software and associated documentation files (the "Software"), to deal
 in the Software without restriction, including without limitation the rights
 to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 copies of the Software, and to permit persons to whom the Software is
 furnished to do so, subject to the following conditions:
 
 The above copyright notice and this permission notice shall be included in
 all copies or substantial portions of the Software.
 
 THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN
 THE SOFTWARE.
 ****************************************************************************/

#include "HelloWorldScene.h"

USING_NS_CC;
using namespace carddemo;

Scene* HelloWorld::createScene()
{
    return HelloWorld::create();
}

bool HelloWorld::init()
{
    if (!Scene::init())
    {
        return false;
    }

    _animationLocked = false;
    _boardView = GameBoardView::create(&_gameState);
    addChild(_boardView);

    _boardView->setCardClickCallback([this](const std::string& cardId) {
        onCardClicked(cardId);
    });
    _boardView->setUndoCallback([this]() {
        onUndoClicked();
    });
    _boardView->setResetCallback([this]() {
        onResetClicked();
    });

    _boardView->syncFromState();
    updateHint("Demo sample loaded: the lower cards cover the upper cards. Start from the bottom 3 / 2. In the stack area, you must switch 4 -> A first, then 3.");

    return true;
}

void HelloWorld::onCardClicked(const std::string& cardId)
{
    if (_animationLocked)
    {
        return;
    }

    const CardData* card = _gameState.getCard(cardId);
    if (card == nullptr)
    {
        updateHint("Card not found.");
        return;
    }

    MoveRecord record;
    std::string reason;
    bool success = false;

    if (card->zone == CardZone::Reserve)
    {
        success = _gameState.tryUseReserveCard(cardId, record, reason);
    }
    else if (card->zone == CardZone::Tableau)
    {
        success = _gameState.tryPlayTableauCard(cardId, record, reason);
    }

    if (!success)
    {
        updateHint(reason.empty() ? "This move is not allowed." : reason);
        return;
    }

    _animationLocked = true;
    _boardView->animatePlay(record, [this, record]() {
        _animationLocked = false;
        updateHint(buildMoveMessage(record));
    });
}

void HelloWorld::onUndoClicked()
{
    if (_animationLocked)
    {
        return;
    }

    MoveRecord record;
    if (!_gameState.undo(record))
    {
        updateHint("No undo record available.");
        return;
    }

    _animationLocked = true;
    _boardView->animateUndo(record, [this]() {
        _animationLocked = false;
        updateHint(StringUtils::format("Undo complete. Score restored to %d, redo count restored to %d.",
            _gameState.getScore(),
            _gameState.getRedoCount()));
    });
}

void HelloWorld::onResetClicked()
{
    if (_animationLocked)
    {
        return;
    }

    _gameState.reset();
    _boardView->syncFromState();
    updateHint("Board reset to the fixed K-3-3-3-3-2 sample. Stack order is still 4 -> A -> 3. Score is back to 0, redo count is back to 100.");
}

void HelloWorld::updateHint(const std::string& text)
{
    std::string finalText = text;
    if (_gameState.getRemainingTableauCount() == 0)
    {
        finalText += "\nYou Win!";
    }

    _boardView->setHintText(finalText);
    _boardView->syncFromState();
}

std::string HelloWorld::buildMoveMessage(const MoveRecord& record) const
{
    const CardData* movedCard = _gameState.getCard(record.movedCardId);
    if (movedCard == nullptr)
    {
        return "Action complete.";
    }

    std::string actionText;
    if (record.type == ActionType::ReserveToWaste)
    {
        const CardData* currentTopCard = _gameState.getWasteTopCard();
        if (currentTopCard != nullptr && currentTopCard->specialType == SpecialCardType::Any)
        {
            actionText = "Any card is now the top card and can match any tableau card: ";
        }
        else
        {
            actionText = "Stack card replaced the top card: ";
        }
    }
    else if (record.type == ActionType::ReserveBonus)
    {
        actionText = "Special stack card activated: ";
    }
    else
    {
        actionText = "Tableau match succeeded, new top card: ";
    }

    std::string finalText = actionText + CardRule::cardToText(*movedCard);
    if (record.type == ActionType::ReserveBonus)
    {
        finalText += StringUtils::format("\nRedo count is now %d.", _gameState.getRedoCount());
    }
    else if (record.type == ActionType::TableauToWaste)
    {
        const int gainedScore = _gameState.getScore() - record.scoreBefore;
        finalText += StringUtils::format("\nScore +%d, total score: %d.", gainedScore, _gameState.getScore());
    }

    if (!record.flippedCardIds.empty())
    {
        finalText += StringUtils::format("\nRevealed %d covered card(s).", static_cast<int>(record.flippedCardIds.size()));
    }
    return finalText;
}
