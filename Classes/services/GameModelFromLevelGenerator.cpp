#include "services/GameModelFromLevelGenerator.h"
#include "models/GameModel.h"
#include "models/CardModel.h"
#include "cocos2d.h" 

USING_NS_CC;

GameModel* GameModelFromLevelGenerator::generate(const LevelConfig& config)
{
    GameModel* model = new GameModel();
    int globalIdCounter = 0; // 唯一ID计数器

    // 生成主牌区数据 (从 Config 读取)
    for (const auto& cfg : config.playField)
    {
        CardModel card;
        card.cardId = globalIdCounter++;
        card.face = cfg.face;
        card.suit = cfg.suit;
        card.position = cfg.position;
        card.isRemoved = false;

        model->playFieldCards.push_back(card);
    }

    // 生成牌堆数据 (从 Config 读取)
    for (const auto& cfg : config.stack)
    {
        CardModel card;
        card.cardId = globalIdCounter++;
        card.face = cfg.face;
        card.suit = cfg.suit;
        card.position = cfg.position;
        card.isRemoved = false;

        model->stackCards.push_back(card);
    }

    // 打印日志帮助调试
    CCLOG("Debug: Generator finished. PlayField: %d, Stack: %d",
        (int)model->playFieldCards.size(), (int)model->stackCards.size());

    return model;
}