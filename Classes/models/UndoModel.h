#pragma once
#include "cocos2d.h"
/**
 * @brief 撤销操作数据模型
 *
 * 用于表示一次卡牌移动操作的数据结构，
 * 包含卡牌ID、移动起始位置和移动目标位置。
 * 使用场景：在撤销管理器中记录和传递卡牌移动信息。
 */
struct UndoModel
{
    int cardId;
    cocos2d::Vec2 fromPos;
    cocos2d::Vec2 toPos;
};
