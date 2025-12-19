#pragma once

#include "cocos2d.h"
#include "ui/CocosGUI.h"
#include <functional>
#include <vector>
/**
 * @brief 游戏视图类
 *
 * 负责整个游戏界面的渲染和显示，包括游戏区域、堆叠区、UI元素等，
 * 处理用户的界面交互，并向控制器转发用户操作事件。
 * 使用场景：作为游戏的主要界面容器，展示所有游戏元素。
 */
class GameModel;
class CardView;

class GameView : public cocos2d::Node
{
public:
    static GameView* create(GameModel* model);

    // 回调设置
    void setOnPlayFieldCardClick(std::function<void(int)> callback);
    void setOnStackCardClick(std::function<void(int)> callback);
    void setOnUndoClick(std::function<void()> callback);

    // 初始化
    void initBackground();
    void initPlayField();

    // 动画控制
    void playMatchAnimation(int cardId);
    void playShakeAnimation(int cardId); 
    void moveCardToPosition(int cardId, const cocos2d::Vec2& targetPos, std::function<void()> callback = nullptr);
    void setCardZOrder(int cardId, int zOrder);

    // UI 更新
    void updateTopCard(int cardId);
    void setDebugInfo(const std::string& info);
    cocos2d::Label* getTopCardLabel();

    // 查找
    CardView* getCardViewById(int cardId);

private:
    bool init(GameModel* model);
    void createUI();

private:
    GameModel* _gameModel = nullptr;

    std::vector<CardView*> _playFieldCards;
    std::vector<CardView*> _stackCards;

    cocos2d::LayerColor* _mainAreaBackground = nullptr;
    cocos2d::LayerColor* _stackAreaBackground = nullptr;

    std::function<void(int)> _onPlayFieldCardClick;
    std::function<void(int)> _onStackCardClick;
    std::function<void()> _onUndoClick;

    cocos2d::ui::Button* _undoButton = nullptr;
    cocos2d::Label* _debugLabel = nullptr;
    cocos2d::Label* _topCardLabel = nullptr;
};