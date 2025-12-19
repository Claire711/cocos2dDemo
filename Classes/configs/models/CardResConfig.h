#pragma once
#include <string>
#include "utils/CardUtils.h"
/**
 * @brief 卡牌资源配置命名空间
 *
 * 提供卡牌相关资源的路径计算和配置信息，包括卡牌背面图片、牌面纹理、花色纹理等。
 * 通过卡牌的牌面、花色等属性动态生成对应的资源路径，用于加载卡牌的纹理资源。
 */
namespace CardResConfig
{
    // 牌背
    static const std::string CARD_BACK = "res/card_general.png";

    // 花色 → 颜色
    inline std::string getColorBySuit(CardSuitType suit)
    {
        switch (suit)
        {
        case CST_CLUBS:
        case CST_SPADES:
            return "black";

        case CST_DIAMONDS:
        case CST_HEARTS:
            return "red";

        default:
            return "black";
        }
    }

    // 点数 → 文件名字符串
    inline std::string getFaceName(CardFaceType face)
    {
        switch (face)
        {
        case CFT_ACE:   return "A";
        case CFT_TWO:   return "2";
        case CFT_THREE: return "3";
        case CFT_FOUR:  return "4";
        case CFT_FIVE:  return "5";
        case CFT_SIX:   return "6";
        case CFT_SEVEN: return "7";
        case CFT_EIGHT: return "8";
        case CFT_NINE:  return "9";
        case CFT_TEN:   return "10";
        case CFT_JACK:  return "J";
        case CFT_QUEEN: return "Q";
        case CFT_KING:  return "K";
        default:        return "";
        }
    }

    /**
     * 获取牌面（数字/字母）纹理
     *
     * @param face 点数
     * @param suit 花色（决定红/黑）
     * @param big  是否大号（true=big，false=small）
     */
    inline std::string getFaceTexture(
        CardFaceType face,
        CardSuitType suit,
        bool big = true)
    {
        std::string size = big ? "big" : "small";
        std::string color = getColorBySuit(suit);
        std::string name = getFaceName(face);

        return "res/number/" + size + "_" + color + "_" + name + ".png";
    }

    // 获取花色纹理
     
    inline std::string getSuitTexture(CardSuitType suit)
    {
        switch (suit)
        {
        case CST_CLUBS:    return "res/suits/club.png";
        case CST_DIAMONDS: return "res/suits/diamond.png";
        case CST_HEARTS:   return "res/suits/heart.png";
        case CST_SPADES:   return "res/suits/spade.png";
        default:           return "";
        }
    }
}
