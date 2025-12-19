#pragma once

#include "cocos2d.h"
#include <functional>
#include "utils/GameConstants.h" 
/**
 * @brief 卡牌视图类
 *
 * 负责在屏幕上渲染和显示一张卡牌，处理卡牌的点击交互，
 * 管理卡牌的正面和背面显示，以及相关的视觉表现。
 * 使用场景：在游戏界面中显示单张卡牌时使用。
 */
class CardView : public cocos2d::Node
{
public:
    static CardView* create(
        int cardId,
        CardFaceType face,
        CardSuitType suit,
        const cocos2d::Vec2& position
    );
    /**
 * @brief 获取卡牌ID
 * @return 卡牌的唯一标识符
 */
    int getCardId() const { return _cardId; }

    // 设置点击回调
    void setClickCallback(std::function<void(int)> callback);

    void showFront();
    void showBack();

private:
    bool init(
        int cardId,
        CardFaceType face,
        CardSuitType suit,
        const cocos2d::Vec2& position
    );
    //初始化触摸交互,设置卡牌的触摸事件监听器，处理用户点击操作
    void initTouch();

private:
    int _cardId = -1;
    CardFaceType _face;
    CardSuitType _suit;

    cocos2d::Sprite* _cardSprite = nullptr;
    std::function<void(int)> _clickCallback;
};