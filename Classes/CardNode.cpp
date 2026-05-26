#include "CardNode.h"

#include <algorithm>
#include <new>

USING_NS_CC;
using namespace carddemo;

namespace
{
    const float kCardWidth = 182.0f;
    const float kCardHeight = 282.0f;

    std::string buildNumberTexturePath(const CardData& card, bool big)
    {
        const std::string color = CardRule::isRed(card.suit) ? "red" : "black";
        const std::string sizeKey = big ? "big" : "small";
        return StringUtils::format("res/number/%s_%s_%s.png", sizeKey.c_str(), color.c_str(), CardRule::numberTextureKey(card.rank).c_str());
    }

    std::string buildSuitTexturePath(CardSuit suit)
    {
        return StringUtils::format("res/suits/%s.png", CardRule::suitTextureKey(suit).c_str());
    }
}

CardNode* CardNode::create()
{
    CardNode* ret = new (std::nothrow) CardNode();
    if (ret != nullptr && ret->init())
    {
        ret->autorelease();
        return ret;
    }

    CC_SAFE_DELETE(ret);
    return nullptr;
}

bool CardNode::init()
{
    if (!Node::init())
    {
        return false;
    }

    setContentSize(Size(kCardWidth, kCardHeight));

    _background = Sprite::create("res/card_general.png");
    if (_background == nullptr)
    {
        return false;
    }

    _background->setPosition(Vec2(kCardWidth * 0.5f, kCardHeight * 0.5f));
    addChild(_background, 0);

    _faceLayer = Node::create();
    addChild(_faceLayer, 1);

    _backOverlay = LayerColor::create(Color4B(39, 88, 163, 220), 150, 240);
    _backOverlay->setIgnoreAnchorPointForPosition(false);
    _backOverlay->setAnchorPoint(Vec2(0.5f, 0.5f));
    _backOverlay->setPosition(Vec2(kCardWidth * 0.5f, kCardHeight * 0.5f));
    addChild(_backOverlay, 2);

    _outline = DrawNode::create();
    addChild(_outline, 3);

    return true;
}

void CardNode::refresh(const CardData& card, bool isTopCard, bool isPlayable)
{
    _faceLayer->removeAllChildren();
    _outline->clear();

    _background->setColor(Color3B::WHITE);
    _backOverlay->setVisible(!card.faceUp);
    _faceLayer->setVisible(card.faceUp);

    if (card.faceUp)
    {
        if (card.specialType != SpecialCardType::None)
        {
            const std::string mainText = CardRule::specialCardToText(card.specialType);
            const Color4B accentColor = card.specialType == SpecialCardType::Any
                ? Color4B(121, 74, 196, 255)
                : Color4B(235, 131, 36, 255);

            Label* cornerLabel = Label::createWithSystemFont(mainText, "Arial", card.specialType == SpecialCardType::Any ? 24 : 22);
            if (cornerLabel != nullptr)
            {
                cornerLabel->setAnchorPoint(Vec2(0.0f, 1.0f));
                cornerLabel->setTextColor(accentColor);
                cornerLabel->setPosition(Vec2(18.0f, kCardHeight - 14.0f));
                _faceLayer->addChild(cornerLabel);
            }

            Label* centerLabel = Label::createWithSystemFont(mainText, "Arial", card.specialType == SpecialCardType::Any ? 58 : 66);
            if (centerLabel != nullptr)
            {
                centerLabel->setTextColor(accentColor);
                centerLabel->setPosition(Vec2(kCardWidth * 0.5f, 154.0f));
                _faceLayer->addChild(centerLabel);
            }

            const std::string subtitle = card.specialType == SpecialCardType::Any ? "Wild Card" : "Redo +3";
            Label* subtitleLabel = Label::createWithSystemFont(subtitle, "Arial", 22);
            if (subtitleLabel != nullptr)
            {
                subtitleLabel->setTextColor(Color4B(90, 90, 90, 255));
                subtitleLabel->setPosition(Vec2(kCardWidth * 0.5f, 104.0f));
                _faceLayer->addChild(subtitleLabel);
            }
        }
        else
        {
            Sprite* smallNumber = Sprite::create(buildNumberTexturePath(card, false));
            if (smallNumber != nullptr)
            {
                smallNumber->setAnchorPoint(Vec2(0.0f, 1.0f));
                smallNumber->setPosition(Vec2(18.0f, kCardHeight - 14.0f));
                _faceLayer->addChild(smallNumber);
            }

            Sprite* smallSuit = Sprite::create(buildSuitTexturePath(card.suit));
            if (smallSuit != nullptr)
            {
                smallSuit->setAnchorPoint(Vec2(1.0f, 1.0f));
                smallSuit->setScale(0.62f);
                smallSuit->setPosition(Vec2(kCardWidth - 18.0f, kCardHeight - 18.0f));
                _faceLayer->addChild(smallSuit);
            }

            Sprite* bigNumber = Sprite::create(buildNumberTexturePath(card, true));
            if (bigNumber != nullptr)
            {
                const Size bigNumberSize = bigNumber->getContentSize();
                const float maxDisplayWidth = 140.0f;
                const float maxDisplayHeight = 130.0f;
                const float widthScale = maxDisplayWidth / std::max(bigNumberSize.width, 1.0f);
                const float heightScale = maxDisplayHeight / std::max(bigNumberSize.height, 1.0f);
                bigNumber->setScale(std::min(1.0f, std::min(widthScale, heightScale)));
                bigNumber->setPosition(Vec2(kCardWidth * 0.5f, kCardHeight * 0.5f));
                _faceLayer->addChild(bigNumber);
            }
        }
    }
    else
    {
        _background->setColor(Color3B(225, 225, 225));
    }

    Color4F outlineColor;
    bool drawOutline = false;

    if (isTopCard)
    {
        outlineColor = Color4F(0.25f, 0.82f, 1.0f, 1.0f);
        drawOutline = true;
    }
    else if (isPlayable && card.zone == CardZone::Tableau)
    {
        outlineColor = Color4F(0.35f, 1.0f, 0.35f, 1.0f);
        drawOutline = true;
    }
    else if (isPlayable && card.zone == CardZone::Reserve)
    {
        outlineColor = Color4F(1.0f, 0.84f, 0.25f, 1.0f);
        drawOutline = true;
    }

    if (drawOutline)
    {
        Vec2 points[4] = {
            Vec2(5.0f, 5.0f),
            Vec2(kCardWidth - 5.0f, 5.0f),
            Vec2(kCardWidth - 5.0f, kCardHeight - 5.0f),
            Vec2(5.0f, kCardHeight - 5.0f)
        };
        _outline->drawPoly(points, 4, true, outlineColor);
    }
}

Rect CardNode::getWorldRect() const
{
    Vec2 worldOrigin = convertToWorldSpace(Vec2::ZERO);
    return Rect(worldOrigin.x, worldOrigin.y, getContentSize().width, getContentSize().height);
}

float CardNode::cardWidth()
{
    return kCardWidth;
}

float CardNode::cardHeight()
{
    return kCardHeight;
}
