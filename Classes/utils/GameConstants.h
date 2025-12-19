#pragma once
/**
 * @brief 游戏常量定义头文件
 *
 * 定义游戏中使用的枚举类型和相关常量，包括卡牌花色和面值的枚举。
 * 使用场景：在整个游戏项目中，需要引用卡牌类型和花色时使用。
 */

// 花色枚举
enum CardSuitType {
    CST_NONE = -1, 
    CST_CLUBS,
    CST_DIAMONDS,
    CST_HEARTS,
    CST_SPADES,
    CST_NUM_CARD_SUIT_TYPES // 辅助计数用
};

// 牌面点数枚举
enum CardFaceType {
    CFT_NONE = -1,
    CFT_ACE = 1, 
    CFT_TWO,
    CFT_THREE,
    CFT_FOUR,
    CFT_FIVE,
    CFT_SIX,
    CFT_SEVEN,
    CFT_EIGHT,
    CFT_NINE,
    CFT_TEN,
    CFT_JACK,
    CFT_QUEEN,
    CFT_KING,
    CFT_NUM_CARD_FACE_TYPES
};