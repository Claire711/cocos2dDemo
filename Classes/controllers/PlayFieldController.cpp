#include "controllers/PlayFieldController.h"
#include "models/GameModel.h"
#include "views/GameView.h"

// 构造与析构
PlayFieldController::PlayFieldController() {}
PlayFieldController::~PlayFieldController() {}
/**
 * 初始化控制器
 * @param model 游戏数据模型指针，用于访问游戏数据
 * @param view 游戏视图指针，用于更新游戏界面
 */
void PlayFieldController::init(GameModel* model, GameView* view)
{
    _gameModel = model;
    _gameView = view;
}
/**
 * 初始化游戏区域视图
 * 调用视图层方法完成游戏区域的初始渲染
 */
void PlayFieldController::initView()
{
    if (_gameView) {
        _gameView->initPlayField();
    }
}
/**
 * 处理卡牌点击事件
 * @param cardId 被点击卡牌的唯一标识
 * @return 事件处理结果（始终返回true表示已处理）
 */
bool PlayFieldController::handleCardClick(int cardId)
{
    if (!_gameModel) return false;// 模型为空时不处理

    if (_gameView)
    {
        _gameView->playMatchAnimation(cardId); // 播放卡牌匹配动画
    }

    return true;
}