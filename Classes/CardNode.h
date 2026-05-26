#ifndef __CARD_NODE_H__
#define __CARD_NODE_H__

#include "CardTypes.h"
#include "cocos2d.h"

class CardNode : public cocos2d::Node
{
public:
    static CardNode* create();

    virtual bool init();

    void refresh(const carddemo::CardData& card, bool isTopCard, bool isPlayable);
    cocos2d::Rect getWorldRect() const;

    static float cardWidth();
    static float cardHeight();

private:
    cocos2d::Sprite* _background;
    cocos2d::Node* _faceLayer;
    cocos2d::LayerColor* _backOverlay;
    cocos2d::DrawNode* _outline;
};

#endif // __CARD_NODE_H__
