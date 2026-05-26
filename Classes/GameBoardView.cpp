#include "GameBoardView.h"

#include <algorithm>
#include <cmath>
#include <new>
#include <utility>
#include <vector>

USING_NS_CC;
using namespace carddemo;

namespace
{
    Vec2 makeBottomLeft(float centerX, float centerY)
    {
        return Vec2(centerX - CardNode::cardWidth() * 0.5f, centerY - CardNode::cardHeight() * 0.5f);
    }
}

GameBoardView* GameBoardView::create(GameState* gameState)
{
    GameBoardView* ret = new (std::nothrow) GameBoardView();
    if (ret != nullptr && ret->init(gameState))
    {
        ret->autorelease();
        return ret;
    }

    CC_SAFE_DELETE(ret);
    return nullptr;
}

bool GameBoardView::init(GameState* gameState)
{
    if (!Node::init())
    {
        return false;
    }

    _gameState = gameState;
    _hintLabel = nullptr;
    _progressLabel = nullptr;
    _winLabel = nullptr;
    _inputEnabled = true;

    buildBoard();
    buildButtons();
    buildCards();
    buildTouchHandler();

    return true;
}

void GameBoardView::setCardClickCallback(const CardClickCallback& callback)
{
    _cardClickCallback = callback;
}

void GameBoardView::setUndoCallback(const SimpleCallback& callback)
{
    _undoCallback = callback;
}

void GameBoardView::setResetCallback(const SimpleCallback& callback)
{
    _resetCallback = callback;
}

void GameBoardView::syncFromState()
{
    const std::vector<std::string>& cardIds = _gameState->getAllCardOrder();
    for (size_t i = 0; i < cardIds.size(); ++i)
    {
        syncCardNode(cardIds[i], true);
    }

    updateProgressText();
}

void GameBoardView::animatePlay(const MoveRecord& record, const std::function<void()>& onDone)
{
    setInputEnabled(false);
    syncWithoutMovingCard(record.movedCardId);

    CardNode* movingNode = _cardNodes[record.movedCardId];
    const CardData* movedCard = _gameState->getCard(record.movedCardId);
    if (movingNode == nullptr || movedCard == nullptr)
    {
        syncFromState();
        setInputEnabled(true);
        if (onDone)
        {
            onDone();
        }
        return;
    }

    movingNode->stopAllActions();
    movingNode->refresh(*movedCard, true, false);
    movingNode->setLocalZOrder(300);

    const Vec2 startPosition = movingNode->getPosition();
    const Vec2 targetPosition = record.animationTargetSlotId.empty()
        ? getPositionForCard(*movedCard)
        : getPositionForSlotId(record.animationTargetSlotId);
    const float moveDistanceY = std::fabs(startPosition.y - targetPosition.y);
    const float jumpHeight = std::max(95.0f, std::min(220.0f, moveDistanceY * 0.35f + 70.0f));
    movingNode->setVisible(true);
    movingNode->setScale(1.0f);

    movingNode->runAction(Sequence::create(
        Spawn::create(
            EaseSineInOut::create(JumpTo::create(0.42f, targetPosition, jumpHeight, 1)),
            Sequence::create(
                ScaleTo::create(0.14f, 1.08f),
                ScaleTo::create(0.28f, 1.0f),
                nullptr),
            nullptr),
        CallFunc::create([this, onDone]() {
            syncFromState();
            setInputEnabled(true);
            if (onDone)
            {
                onDone();
            }
        }),
        nullptr));
}

void GameBoardView::animateUndo(const MoveRecord& record, const std::function<void()>& onDone)
{
    setInputEnabled(false);
    syncWithoutMovingCard(record.movedCardId);

    CardNode* movingNode = _cardNodes[record.movedCardId];
    const CardData* movedCard = _gameState->getCard(record.movedCardId);
    if (movingNode == nullptr || movedCard == nullptr)
    {
        syncFromState();
        setInputEnabled(true);
        if (onDone)
        {
            onDone();
        }
        return;
    }

    movingNode->stopAllActions();
    movingNode->refresh(*movedCard, false, isCardPlayable(*movedCard));
    movingNode->setLocalZOrder(300);
    movingNode->setVisible(true);
    movingNode->setScale(1.0f);

    const Vec2 targetPosition = getPositionForCard(*movedCard);
    movingNode->runAction(Sequence::create(
        EaseSineOut::create(MoveTo::create(0.25f, targetPosition)),
        CallFunc::create([this, onDone]() {
            syncFromState();
            setInputEnabled(true);
            if (onDone)
            {
                onDone();
            }
        }),
        nullptr));
}

void GameBoardView::setHintText(const std::string& text)
{
    if (_hintLabel != nullptr)
    {
        _hintLabel->setString(text);
    }
}

void GameBoardView::setInputEnabled(bool enabled)
{
    _inputEnabled = enabled;
}

void GameBoardView::buildBoard()
{
    LayerColor* background = LayerColor::create(Color4B(12, 74, 41, 255), 1080, 2080);
    addChild(background, -100);

    LayerColor* tableauArea = LayerColor::create(Color4B(24, 108, 61, 120), 1080, 1500);
    tableauArea->setPosition(Vec2(0.0f, 580.0f));
    addChild(tableauArea, -90);

    LayerColor* handArea = LayerColor::create(Color4B(15, 57, 34, 150), 1080, 580);
    handArea->setPosition(Vec2::ZERO);
    addChild(handArea, -90);

    DrawNode* splitLine = DrawNode::create();
    splitLine->drawLine(Vec2(40.0f, 580.0f), Vec2(1040.0f, 580.0f), Color4F(1.0f, 1.0f, 1.0f, 0.35f));
    addChild(splitLine, -80);

    Label* title = Label::createWithSystemFont("纸牌程序", "Arial", 44);
    title->setAnchorPoint(Vec2(0.5f, 1.0f));
    title->setPosition(Vec2(540.0f, 2035.0f));
    addChild(title, 100);

    Label* tableauTitle = Label::createWithSystemFont("", "Arial", 30);
    tableauTitle->setAnchorPoint(Vec2(0.0f, 1.0f));
    tableauTitle->setPosition(Vec2(60.0f, 1945.0f));
    addChild(tableauTitle, 100);

    Label* handTitle = Label::createWithSystemFont("", "Arial", 30);
    handTitle->setAnchorPoint(Vec2(0.0f, 1.0f));
    handTitle->setPosition(Vec2(60.0f, 545.0f));
    addChild(handTitle, 100);

    _hintLabel = Label::createWithSystemFont("", "Arial", 24);
    _hintLabel->setAnchorPoint(Vec2(0.0f, 1.0f));
    _hintLabel->setPosition(Vec2(60.0f, 495.0f));
    _hintLabel->setDimensions(760.0f, 0.0f);
    _hintLabel->setAlignment(TextHAlignment::LEFT, TextVAlignment::TOP);
    addChild(_hintLabel, 100);

    _progressLabel = Label::createWithSystemFont("", "Arial", 22);
    _progressLabel->setAnchorPoint(Vec2(0.0f, 1.0f));
    _progressLabel->setPosition(Vec2(60.0f, 1870.0f));
    _progressLabel->setAlignment(TextHAlignment::LEFT, TextVAlignment::TOP);
    addChild(_progressLabel, 100);

    _winLabel = Label::createWithSystemFont("You Win!", "Arial", 86);
    _winLabel->setTextColor(Color4B(255, 239, 120, 255));
    _winLabel->setPosition(Vec2(540.0f, 960.0f));
    _winLabel->setVisible(false);
    addChild(_winLabel, 160);

    Label* stackLabel = Label::createWithSystemFont("", "Arial", 28);
    stackLabel->setAnchorPoint(Vec2(0.5f, 0.0f));
    stackLabel->setPosition(Vec2(180.0f, 340.0f));
    addChild(stackLabel, 100);

    Label* wasteLabel = Label::createWithSystemFont("", "Arial", 28);
    wasteLabel->setAnchorPoint(Vec2(0.5f, 0.0f));
    wasteLabel->setPosition(Vec2(650.0f, 340.0f));
    addChild(wasteLabel, 100);

    _slotPositions["waste"] = makeBottomLeft(650.0f, 190.0f);
    _slotPositions["reserve_1"] = makeBottomLeft(150.0f, 190.0f);
    _slotPositions["reserve_2"] = makeBottomLeft(220.0f, 190.0f);
    _slotPositions["reserve_3"] = makeBottomLeft(290.0f, 190.0f);

    _slotPositions["table_top_left"] = makeBottomLeft(220.0f, 1460.0f);
    _slotPositions["table_mid_left"] = makeBottomLeft(280.0f, 1260.0f);
    _slotPositions["table_bottom_left"] = makeBottomLeft(340.0f, 1045.0f);
    _slotPositions["table_top_right"] = makeBottomLeft(860.0f, 1460.0f);
    _slotPositions["table_mid_right"] = makeBottomLeft(800.0f, 1260.0f);
    _slotPositions["table_bottom_right"] = makeBottomLeft(740.0f, 1045.0f);
}

void GameBoardView::buildButtons()
{
    Label* undoLabel = Label::createWithSystemFont("回退", "Arial", 34);
    MenuItemLabel* undoItem = MenuItemLabel::create(undoLabel, [this](Ref*) {
        if (_undoCallback)
        {
            _undoCallback();
        }
    });
    undoItem->setPosition(Vec2(960.0f, 240.0f));

    Label* resetLabel = Label::createWithSystemFont("重来", "Arial", 34);
    MenuItemLabel* resetItem = MenuItemLabel::create(resetLabel, [this](Ref*) {
        if (_resetCallback)
        {
            _resetCallback();
        }
    });
    resetItem->setPosition(Vec2(960.0f, 130.0f));

    Menu* menu = Menu::create(undoItem, resetItem, nullptr);
    menu->setPosition(Vec2::ZERO);
    addChild(menu, 200);
}

void GameBoardView::buildCards()
{
    const std::vector<std::string>& cardIds = _gameState->getAllCardOrder();
    for (size_t i = 0; i < cardIds.size(); ++i)
    {
        CardNode* cardNode = CardNode::create();
        _cardNodes[cardIds[i]] = cardNode;
        addChild(cardNode, 1);
    }
}

void GameBoardView::buildTouchHandler()
{
    EventListenerTouchOneByOne* listener = EventListenerTouchOneByOne::create();
    listener->setSwallowTouches(false);
    listener->onTouchBegan = [this](Touch* touch, Event*) {
        if (!_inputEnabled)
        {
            return false;
        }

        const std::string cardId = hitTestCard(touch->getLocation());
        if (cardId.empty())
        {
            return false;
        }

        if (_cardClickCallback)
        {
            _cardClickCallback(cardId);
        }
        return true;
    };

    _eventDispatcher->addEventListenerWithSceneGraphPriority(listener, this);
}

void GameBoardView::syncCardNode(const std::string& cardId, bool updatePosition)
{
    CardNode* node = _cardNodes[cardId];
    const CardData* card = _gameState->getCard(cardId);
    const CardData* topCard = _gameState->getWasteTopCard();

    if (node == nullptr || card == nullptr)
    {
        return;
    }

    if (card->zone == CardZone::Consumed)
    {
        node->setVisible(false);
        return;
    }

    const bool isTopCard = topCard != nullptr && topCard->id == cardId;
    node->refresh(*card, isTopCard, isCardPlayable(*card));
    node->setLocalZOrder(getZOrderForCard(*card));
    node->setVisible(getPositionForCard(*card) != Vec2::ZERO || card->zone == CardZone::Waste);

    if (updatePosition)
    {
        node->setPosition(getPositionForCard(*card));
    }
}

void GameBoardView::syncWithoutMovingCard(const std::string& movingCardId)
{
    const std::vector<std::string>& cardIds = _gameState->getAllCardOrder();
    for (size_t i = 0; i < cardIds.size(); ++i)
    {
        if (cardIds[i] == movingCardId)
        {
            continue;
        }
        syncCardNode(cardIds[i], true);
    }

    updateProgressText();
}

void GameBoardView::updateProgressText()
{
    const CardData* topCard = _gameState->getWasteTopCard();
    std::string topText = topCard != nullptr ? CardRule::cardToText(*topCard) : "None";

    _progressLabel->setString(StringUtils::format(
        "Top Card: %s\nScore: %d    Redo: %d    Undo Steps: %d\nTableau Left: %d    Stack Left: %d",
        topText.c_str(),
        _gameState->getScore(),
        _gameState->getRedoCount(),
        _gameState->getHistoryCount(),
        _gameState->getRemainingTableauCount(),
        _gameState->getRemainingReserveCount()));

    if (_winLabel != nullptr)
    {
        _winLabel->setVisible(_gameState->getRemainingTableauCount() == 0);
    }
}

Vec2 GameBoardView::getPositionForSlotId(const std::string& slotId) const
{
    std::unordered_map<std::string, Vec2>::const_iterator it = _slotPositions.find(slotId);
    if (it == _slotPositions.end())
    {
        return Vec2::ZERO;
    }

    return it->second;
}

Vec2 GameBoardView::getPositionForCard(const CardData& card) const
{
    if (card.zone == CardZone::Consumed)
    {
        return Vec2::ZERO;
    }

    if (card.zone == CardZone::Waste)
    {
        return getPositionForSlotId("waste");
    }

    return getPositionForSlotId(card.currentSlotId);
}

int GameBoardView::getZOrderForCard(const CardData& card) const
{
    if (card.zone == CardZone::Consumed)
    {
        return -10;
    }

    if (card.zone == CardZone::Waste)
    {
        const std::vector<std::string>& wasteStack = _gameState->getWasteStack();
        for (size_t i = 0; i < wasteStack.size(); ++i)
        {
            if (wasteStack[i] == card.id)
            {
                return 100 + static_cast<int>(i);
            }
        }
        return 100;
    }

    if (card.zone == CardZone::Reserve)
    {
        if (card.currentSlotId == "reserve_1") return 70;
        if (card.currentSlotId == "reserve_2") return 71;
        if (card.currentSlotId == "reserve_3") return 72;
        return 70;
    }

    if (card.currentSlotId.find("top") != std::string::npos)
    {
        return 35;
    }

    if (card.currentSlotId.find("mid") != std::string::npos)
    {
        return 45;
    }

    return 55;
}

bool GameBoardView::isCardPlayable(const CardData& card) const
{
    if (card.zone == CardZone::Reserve)
    {
        return _gameState->isReserveCardPlayable(card.id);
    }

    if (card.zone == CardZone::Tableau)
    {
        return _gameState->isTableauCardPlayable(card.id);
    }

    return false;
}

std::string GameBoardView::hitTestCard(const Vec2& worldPoint) const
{
    std::vector<std::pair<int, std::string> > hitCards;
    const std::vector<std::string>& cardIds = _gameState->getAllCardOrder();

    for (size_t i = 0; i < cardIds.size(); ++i)
    {
        const CardData* card = _gameState->getCard(cardIds[i]);
        std::unordered_map<std::string, CardNode*>::const_iterator nodeIt = _cardNodes.find(cardIds[i]);
        if (card == nullptr || nodeIt == _cardNodes.end())
        {
            continue;
        }

        if (card->zone != CardZone::Reserve && card->zone != CardZone::Tableau)
        {
            continue;
        }

        CardNode* cardNode = nodeIt->second;
        if (cardNode != nullptr && cardNode->isVisible() && cardNode->getWorldRect().containsPoint(worldPoint))
        {
            hitCards.push_back(std::make_pair(cardNode->getLocalZOrder(), cardIds[i]));
        }
    }

    if (hitCards.empty())
    {
        return "";
    }

    std::sort(hitCards.begin(), hitCards.end(), [](const std::pair<int, std::string>& a, const std::pair<int, std::string>& b) {
        return a.first > b.first;
    });

    return hitCards.front().second;
}
