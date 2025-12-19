#pragma once
#include <vector>
#include "models/CardModel.h"
#include "cocos2d.h"

// 定义操作类型枚举
enum class ActionType {
    FromStack,
    FromPlayField
};

// 定义游戏操作结构体，用于回退
struct GameAction {
    int movedCardId;
    cocos2d::Vec2 oldPosition; 
    int prevTopCardId;         
    ActionType type;          
};

class GameModel
{
public:
    GameModel() {};
    virtual ~GameModel() {};

    // 核心数据
    std::vector<CardModel> playFieldCards;
    std::vector<CardModel> stackCards;


    // 当前堆叠区顶部卡牌的 ID (-1 表示没有)
    int currentTopCardId = -1;
    cocos2d::Vec2 activePilePosition = cocos2d::Vec2(540, 290);

    // 操作历史记录
    std::vector<GameAction> actionHistory;

    // 辅助获取方法
    const std::vector<CardModel>& getPlayFieldCards() const { return playFieldCards; }
    const std::vector<CardModel>& getStackCards() const { return stackCards; }
};