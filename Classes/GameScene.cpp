#include "GameScene.h"
#include "controllers/GameController.h"
#include "views/GameView.h"
#include "models/GameModel.h"

USING_NS_CC;
/**
 * @brief 创建游戏场景的静态工厂方法
 *
 * 使用GameScene::create()方法创建游戏场景实例，
 * @return 创建成功的游戏场景指针
 */
Scene* GameScene::createScene()
{
    return GameScene::create();
}

bool GameScene::init()
{
    if (!Scene::init())
        return false;

    auto size = Director::getInstance()->getVisibleSize();

    _gameModel = new GameModel();

    // 创建 View (界面)
    _gameView = GameView::create(_gameModel);
    this->addChild(_gameView, 0);

    // 创建 Controller (逻辑) 并开始游戏
    _gameController = new GameController();
    _gameController->startGame(1, _gameView, _gameModel);

    // 调试信息
    updateDebugInfo("Scene Initialized");

    this->scheduleUpdate();
    return true;
}

void GameScene::updateDebugInfo(const std::string& info)
{
    if (_gameView) {
        _gameView->setDebugInfo(info);
    }
}