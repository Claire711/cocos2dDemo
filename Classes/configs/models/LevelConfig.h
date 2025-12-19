#pragma once
#include <vector>
#include "cocos2d.h"
#include "utils/CardUtils.h"
/**
 * @brief 关卡中单张卡牌的配置信息
 *
 * 存储单张卡牌在关卡中的具体配置，包括牌面类型、花色类型以及在游戏场景中的位置。
 * 用于描述卡牌在游戏区或堆叠区的初始状态。
 */
struct LevelCardConfig
{
    CardFaceType face;       // 点数
    CardSuitType suit;       // 花色
    cocos2d::Vec2 position; // 在设计分辨率下的位置
};

class LevelConfig
{
public:
    // 主牌区的牌
    std::vector<LevelCardConfig> playField;

    // 堆牌区的牌
    std::vector<LevelCardConfig> stack;
};
