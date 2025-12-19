#pragma once

#include "cocos2d.h"
#include <functional>

class GameView;
class GameModel;
class CardModel;
/**
 * @brief 游戏主控制器
 *
 * 负责统筹游戏的整体逻辑，包括游戏启动、关卡加载、各类用户交互事件（卡牌点击、撤销操作等）的处理，
 * 协调游戏模型和视图之间的交互，是游戏逻辑的核心控制器。
 * 使用场景：整个游戏运行过程中，管理游戏的主要流程和交互。
 */
class GameController
{
public:
    GameController();
    ~GameController();
    //启动游戏,初始化游戏视图和模型，加载指定关卡并设置各类交互回调
    void startGame(int levelId, GameView* view, GameModel* model);

    // 交互响应
    void onPlayFieldCardClicked(int cardId);
    void onStackCardClicked(int cardId);
    void onUndoClicked();

private:
    void loadLevel(int levelId);

    // 获取数据对象的辅助函数
    CardModel* getCardModelById(int cardId);

    // 判断两张牌是否可以匹配
    bool isMatch(int faceA, int faceB);

private:
    GameView* _gameView = nullptr;
    GameModel* _gameModel = nullptr;
};