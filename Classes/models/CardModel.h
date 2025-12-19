#pragma once
#include "cocos2d.h"
#include "utils/GameConstants.h"
/**
 * @brief 卡牌数据模型类
 *
 * 表示游戏中一张卡牌的所有属性，包括ID、面值、花色、位置和移除状态。
 * 使用场景：在游戏模型和控制器之间传递卡牌数据，以及在视图中渲染卡牌。
 */
class CardModel
{
public:
    int cardId;
    CardFaceType face;
    CardSuitType suit;
    cocos2d::Vec2 position;
    bool isRemoved = false;

    CardModel() : cardId(-1), face(CFT_NONE), suit(CST_NONE), position(cocos2d::Vec2::ZERO) {}

    CardModel(int id, CardFaceType f, CardSuitType s, cocos2d::Vec2 pos)
        : cardId(id), face(f), suit(s), position(pos) {
    }
};