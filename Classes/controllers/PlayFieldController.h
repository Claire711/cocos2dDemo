#pragma once
/**
 * @brief 游戏playfield区域控制器
 *
 * 负责管理游戏中playfield区域的交互逻辑和视图初始化，
 * 处理该区域内卡牌的点击事件，并协调模型与视图之间的交互。
 * 使用场景：游戏运行过程中，对playfield区域的卡牌操作进行控制。
 */
class GameModel;
class GameView;

class PlayFieldController
{
public:
    PlayFieldController();
    ~PlayFieldController(); 

    void init(GameModel* model, GameView* view);
    void initView();
    bool handleCardClick(int cardId);//处理卡牌点击事件

private:
    GameModel* _gameModel = nullptr;//游戏模型指针,用于访问和修改游戏数据，如卡牌信息等
    GameView* _gameView = nullptr;//游戏视图指针,用于更新游戏界面，如播放动画、移动卡牌等
};