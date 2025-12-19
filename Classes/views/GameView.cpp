#include "views/GameView.h"
#include "views/CardView.h"
#include "models/GameModel.h"
#include "configs/models/GameLayoutConfig.h" 
#include "ui/CocosGUI.h"
#include <limits> 

USING_NS_CC;
using namespace ui;
//创建游戏视图的静态工厂方法
GameView* GameView::create(GameModel* model)
{
    auto ret = new (std::nothrow) GameView();
    if (ret && ret->init(model)) {
        ret->autorelease();
        return ret;
    }
    CC_SAFE_DELETE(ret);
    return nullptr;
}
//初始化游戏视图
bool GameView::init(GameModel* model)
{
    if (!Node::init()) return false;
    this->setContentSize(Size(1080, 2080));
    _gameModel = model;
    initBackground();
    createUI();
    initPlayField();
    return true;
}
/**
 * @brief 初始化游戏背景
 *
 * 创建游戏区域和堆叠区的背景色块，用于视觉区分不同区域
 */
void GameView::initBackground()
{
    float width = GameLayoutConfig::kDesignWidth;
    float stackHeight = GameLayoutConfig::kStackHeight;
    float playFieldHeight = GameLayoutConfig::kPlayFieldHeight;
    // 创建堆叠区背景（紫色）
    _stackAreaBackground = LayerColor::create(Color4B(152, 56, 156, 255), width, stackHeight);
    _stackAreaBackground->setPosition(Vec2(0, 0));
    this->addChild(_stackAreaBackground, -10);
    // 创建主游戏区域背景（棕色）
    _mainAreaBackground = LayerColor::create(Color4B(166, 112, 55, 255), width, playFieldHeight);
    _mainAreaBackground->setPosition(Vec2(0, stackHeight));
    this->addChild(_mainAreaBackground, -10);
}
/**
 * @brief 创建UI元素
 *
 * 创建撤销按钮、调试标签和顶部卡牌标签等UI元素
 */
void GameView::createUI()
{
    auto visibleSize = Director::getInstance()->getVisibleSize();

    // 创建撤销按钮
    _undoButton = Button::create();
    _undoButton->setTitleText("Undo");
    _undoButton->setTitleFontSize(60);
    _undoButton->setPosition(Vec2(visibleSize.width - 150, 150));
    _undoButton->setTitleColor(Color3B::WHITE);
    _undoButton->addTouchEventListener([this](Ref* sender, Widget::TouchEventType type) {
        if (type == Widget::TouchEventType::ENDED && _onUndoClick) {
            _onUndoClick();
        }
        });
    this->addChild(_undoButton, 100);

    // 创建调试信息标签
    _debugLabel = Label::createWithSystemFont("Debug...", "Arial", 24);
    _debugLabel->setPosition(Vec2(visibleSize.width / 2, visibleSize.height - 100));
    this->addChild(_debugLabel, 100);

    // 创建顶部卡牌显示标签
    _topCardLabel = Label::createWithSystemFont("Top: None", "Arial", 30);
    _topCardLabel->setPosition(Vec2(200, visibleSize.height - 100));
    this->addChild(_topCardLabel, 100);
}
/**
 * @brief 初始化游戏区域
 *
 * 根据游戏模型数据创建并布局所有卡牌视图，
 * 包括游戏区域卡牌和堆叠区卡牌
 */
void GameView::initPlayField()
{
    if (!_gameModel) return;
    // 清理现有的卡牌视图
    for (auto c : _playFieldCards) { if (c) c->removeFromParent(); }
    _playFieldCards.clear();
    for (auto c : _stackCards) { if (c) c->removeFromParent(); }
    _stackCards.clear();

    //  PlayField 居中计算
    float playFieldOffsetY = 0.0f;
    if (!_gameModel->playFieldCards.empty()) {
        float minY = std::numeric_limits<float>::max();
        float maxY = std::numeric_limits<float>::lowest();
        for (const auto& data : _gameModel->playFieldCards) {
            if (data.position.y < minY) minY = data.position.y;
            if (data.position.y > maxY) maxY = data.position.y;
        }
        float currentCenterY = (minY + maxY) / 2.0f;
        float targetCenterY = GameLayoutConfig::kStackHeight + (GameLayoutConfig::kPlayFieldHeight / 2.0f);
        playFieldOffsetY = targetCenterY - currentCenterY;
    }
    // 创建游戏区域卡牌视图
    for (const auto& data : _gameModel->playFieldCards) {
        Vec2 centeredPosition = data.position + Vec2(0, playFieldOffsetY);
        auto card = CardView::create(data.cardId, data.face, data.suit, centeredPosition);
        if (card) {
            card->setClickCallback(_onPlayFieldCardClick);
            this->addChild(card, 10);
            _playFieldCards.push_back(card);
        }
    }

    // Stack 扇形布局
    int stackCount = _gameModel->stackCards.size();
    if (stackCount > 0) {
        const float kCardSpacing = 80.0f;
        const float kStackAreaCenterY = GameLayoutConfig::kStackHeight / 2.0f;
        const float kScreenCenterX = GameLayoutConfig::kDesignWidth / 4.0f;

        float totalWidth = (stackCount - 1) * kCardSpacing;
        float startX = kScreenCenterX - (totalWidth / 2.0f);

        for (int i = 0; i < stackCount; ++i) {
            const auto& data = _gameModel->stackCards[i];
            Vec2 pos(startX + i * kCardSpacing, kStackAreaCenterY);

            auto card = CardView::create(data.cardId, data.face, data.suit, pos);
            if (card) {
                card->setClickCallback([this](int id) {
                    if (_onStackCardClick) _onStackCardClick(id);
                    });
                this->addChild(card, 50 + i);
                _stackCards.push_back(card);
            }
        }
    }
}
// 事件回调设置方法实现
void GameView::setOnPlayFieldCardClick(std::function<void(int)> callback) { _onPlayFieldCardClick = callback; }
void GameView::setOnStackCardClick(std::function<void(int)> callback) { _onStackCardClick = callback; }
void GameView::setOnUndoClick(std::function<void()> callback) { _onUndoClick = callback; }

void GameView::setCardZOrder(int cardId, int zOrder)
{
    auto card = getCardViewById(cardId);
    if (card) card->setLocalZOrder(zOrder);
}
//播放匹配成功动画
//通过缩放效果表示卡牌匹配成功
void GameView::playMatchAnimation(int cardId)
{
    auto card = getCardViewById(cardId);
    if (card) {
        card->runAction(Sequence::create(ScaleTo::create(0.1f, 1.2f), ScaleTo::create(0.1f, 1.0f), nullptr));
    }
}
//播放匹配失败（摇晃）动画
//通过左右摇晃效果表示卡牌匹配失败
void GameView::playShakeAnimation(int cardId)
{
    auto card = getCardViewById(cardId);
    if (card) {
        // 创建一个简单的左右摇晃动作
        auto moveLeft = MoveBy::create(0.05f, Vec2(-10, 0));
        auto moveRight = MoveBy::create(0.1f, Vec2(20, 0));
        auto moveBack = MoveBy::create(0.05f, Vec2(-10, 0));

        // 组合动作：左 -> 右 -> 左 -> 右 -> 回到原位
        auto seq = Sequence::create(moveLeft, moveRight, moveLeft->clone(), moveRight->clone(), moveBack, nullptr);
        card->runAction(seq);
    }
}
//移动卡牌到指定位置
void GameView::moveCardToPosition(int cardId, const Vec2& targetPos, std::function<void()> callback)
{
    auto card = getCardViewById(cardId);
    if (card) {
        auto move = MoveTo::create(0.2f, targetPos);
        if (callback) card->runAction(Sequence::create(move, CallFunc::create(callback), nullptr));
        else card->runAction(move);
    }
}
//更新顶部卡牌显示
void GameView::updateTopCard(int cardId)
{
    if (_topCardLabel) _topCardLabel->setString("Top: " + std::to_string(cardId));
}
//获取顶部卡牌标签
cocos2d::Label* GameView::getTopCardLabel()
{
    return _topCardLabel;
}
//设置调试信息
void GameView::setDebugInfo(const std::string& info)
{
    if (_debugLabel) _debugLabel->setString(info);
}
//根据卡牌ID获取卡牌视图
CardView* GameView::getCardViewById(int cardId)
{
    for (auto card : _playFieldCards) if (card->getCardId() == cardId) return card;
    for (auto card : _stackCards) if (card->getCardId() == cardId) return card;
    return nullptr;
}