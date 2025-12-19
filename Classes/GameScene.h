#pragma once

#include "cocos2d.h"

class GameController;
class GameView;
class GameModel; 
/**
 * @brief 游戏主场景类
 *
 * 作为游戏的主场景容器，负责初始化和管理游戏的所有组件，
 * 包括游戏控制器、视图和模型，协调它们之间的生命周期和交互。
 * 使用场景：游戏启动时创建的主要场景，承载整个游戏界面。
 */
class GameScene : public cocos2d::Scene
{
public:
    /**
 * @brief 创建游戏场景的静态工厂方法
 *
 * 使用cocos2d-x的CREATE_FUNC宏创建游戏场景实例
 * @return 创建成功的游戏场景指针
 */
    static cocos2d::Scene* createScene();

    /**
     * @brief 初始化游戏场景
     * @return 初始化成功返回true，失败返回false
     */
    virtual bool init() override;

    CREATE_FUNC(GameScene);

    // 用于更新调试信息
    void updateDebugInfo(const std::string& info);

private:
    GameController* _gameController = nullptr;
    GameView* _gameView = nullptr;
    cocos2d::Label* _titleLabel = nullptr;
    GameModel* _gameModel = nullptr;
};