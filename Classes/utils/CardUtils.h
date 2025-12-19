#pragma once

#include "utils/GameConstants.h"
#include <cmath> 
/**
 * @brief 卡牌工具类
 *
 * 提供与卡牌相关的实用功能，包括卡牌匹配判断逻辑。
 * 使用场景：在游戏逻辑中需要判断卡牌是否匹配时使用。
 */
class CardUtils
{
public:
    // 判断两张牌点数是否相差1
    static bool isMatch(CardFaceType a, CardFaceType b)
    {
        // 确保不是无效牌
        if (a == CFT_NONE || b == CFT_NONE) return false;

        // 计算差值的绝对值
        int diff = std::abs((int)a - (int)b);
        return diff == 1;
    }
};