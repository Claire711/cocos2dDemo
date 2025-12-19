#include "controllers/GameController.h"
#include "views/GameView.h"   
#include "models/GameModel.h" 
#include "configs/loaders/LevelConfigLoader.h"
#include "services/GameModelFromLevelGenerator.h" 
#include "configs/models/GameLayoutConfig.h" 
#include <limits> 

USING_NS_CC;

GameController::GameController() {}
GameController::~GameController() {}
/**
 * 开始游戏
 * @param levelId 关卡ID，用于加载对应关卡配置
 * @param view 游戏视图指针，用于更新界面
 * @param model 游戏模型指针，用于管理游戏数据
 */
void GameController::startGame(int levelId, GameView* view, GameModel* model)
{
    _gameView = view;
    _gameModel = model;

    if (_gameView) {
        _gameView->setOnPlayFieldCardClick([this](int cardId) {
            this->onPlayFieldCardClicked(cardId);
            });

        _gameView->setOnStackCardClick([this](int cardId) {
            this->onStackCardClicked(cardId);
            });

        _gameView->setOnUndoClick([this]() {
            this->onUndoClicked();
            });
    }

    loadLevel(levelId);

    if (_gameView) {
        _gameView->initPlayField();
    }
}
/**
 * 加载关卡数据
 * @param levelId 关卡ID，用于读取对应配置
 */
void GameController::loadLevel(int levelId)
{
    if (!_gameModel) return;
    LevelConfig config = LevelConfigLoader::load(levelId);

    _gameModel->playFieldCards.clear();
    _gameModel->stackCards.clear();
    _gameModel->actionHistory.clear();
    _gameModel->currentTopCardId = -1;

  
    _gameModel->activePilePosition = Vec2(700, 290);

    int uniqueIdCounter = 0;
    // 初始化游戏区域卡牌数据
    for (const auto& cfg : config.playField) {
        CardModel card;
        card.cardId = uniqueIdCounter++;
        card.face = cfg.face;
        card.suit = cfg.suit;
        card.position = cfg.position;
        _gameModel->playFieldCards.push_back(card);
    }
    // 初始化牌堆卡牌数据
    for (const auto& cfg : config.stack) {
        CardModel card;
        card.cardId = uniqueIdCounter++;
        card.face = cfg.face;
        card.suit = cfg.suit;
        card.position = cfg.position;
        _gameModel->stackCards.push_back(card);
    }
}
/**
 * 处理牌堆卡牌点击事件
 * @param cardId 被点击的牌堆卡牌ID
 */
void GameController::onStackCardClicked(int cardId)
{
    // 获取点击的卡牌数据
    CardModel* card = getCardModelById(cardId);
    if (!card) return;
    // 记录操作历史（用于撤销功能）
    GameAction action;
    action.movedCardId = cardId;
    action.oldPosition = card->position;
    action.prevTopCardId = _gameModel->currentTopCardId;
    action.type = ActionType::FromStack;

    _gameModel->actionHistory.push_back(action);
    _gameModel->currentTopCardId = cardId;

    if (_gameView) {
        _gameView->setCardZOrder(cardId, 1000 + (int)_gameModel->actionHistory.size());
        _gameView->moveCardToPosition(cardId, _gameModel->activePilePosition);
        _gameView->updateTopCard(cardId);
    }
}

/**
 * 处理游戏区域卡牌点击事件
 * @param cardId 被点击的游戏区域卡牌ID
 */
void GameController::onPlayFieldCardClicked(int cardId)
{
    if (_gameModel->currentTopCardId == -1) {
        if (_gameView) _gameView->playShakeAnimation(cardId);
        return;
    }
    // 获取点击的卡牌和当前顶部卡牌的数据
    CardModel* clickedCard = getCardModelById(cardId);
    CardModel* topCard = getCardModelById(_gameModel->currentTopCardId);

    if (!clickedCard || !topCard) return;
    // 检查两张卡牌是否匹配（牌面数字相差1）
    if (isMatch(clickedCard->face, topCard->face))
    {
        GameAction action;
        action.movedCardId = cardId;
        action.oldPosition = clickedCard->position;
        action.prevTopCardId = _gameModel->currentTopCardId;
        action.type = ActionType::FromPlayField;
        _gameModel->actionHistory.push_back(action);

        _gameModel->currentTopCardId = cardId;

        if (_gameView) {
            _gameView->setCardZOrder(cardId, 1000 + (int)_gameModel->actionHistory.size());
            _gameView->moveCardToPosition(cardId, _gameModel->activePilePosition);
            _gameView->updateTopCard(cardId);
        }
    }
    else {
        if (_gameView) {
            _gameView->playShakeAnimation(cardId);
        }
    }
}
/**
 * 处理撤销操作
 * 将上一步操作还原
 */
void GameController::onUndoClicked()
{
    // 没有操作历史时不处理
    if (_gameModel->actionHistory.empty()) return;
    // 获取最后一次操作
    GameAction lastAction = _gameModel->actionHistory.back();
    _gameModel->actionHistory.pop_back();
    // 恢复顶部卡牌ID为操作前的状态
    _gameModel->currentTopCardId = lastAction.prevTopCardId;

    if (_gameView) {
        Vec2 targetPos = lastAction.oldPosition;

        if (lastAction.type == ActionType::FromPlayField) {
            // 重新计算 PlayField 的垂直偏移量
            float playFieldOffsetY = 0.0f;
            if (!_gameModel->playFieldCards.empty()) {
                float minY = std::numeric_limits<float>::max();
                float maxY = std::numeric_limits<float>::lowest();
                for (const auto& data : _gameModel->playFieldCards) {
                    if (data.position.y < minY) minY = data.position.y;
                    if (data.position.y > maxY) maxY = data.position.y;
                }
                // 计算中心偏移量（使卡牌回到视觉正确位置）
                float currentCenterY = (minY + maxY) / 2.0f;
                float targetCenterY = GameLayoutConfig::kStackHeight + (GameLayoutConfig::kPlayFieldHeight / 2.0f);
                playFieldOffsetY = targetCenterY - currentCenterY;
            }
            // 应用偏移量，使卡牌回到视觉上的正确位置
            targetPos = lastAction.oldPosition + Vec2(0, playFieldOffsetY);
        }
        else if (lastAction.type == ActionType::FromStack) {
            // 重新计算 Stack 的排列位置
            int stackIndex = -1;
            for (size_t i = 0; i < _gameModel->stackCards.size(); ++i) {
                if (_gameModel->stackCards[i].cardId == lastAction.movedCardId) {
                    stackIndex = (int)i;
                    break;
                }
            }
            if (stackIndex != -1) {
                // 计算牌堆排列参数
                const float kCardSpacing = 80.0f;
                const float kStackAreaCenterY = GameLayoutConfig::kStackHeight / 2.0f;
                const float kScreenCenterX = GameLayoutConfig::kDesignWidth / 4.0f;
                float totalWidth = (_gameModel->stackCards.size() - 1) * kCardSpacing;
                float startX = kScreenCenterX - (totalWidth / 2.0f);

                targetPos = Vec2(startX + stackIndex * kCardSpacing, kStackAreaCenterY);
            }
        }
        // 移动卡牌到目标位置
        _gameView->moveCardToPosition(lastAction.movedCardId, targetPos);

        // 恢复卡牌Z轴顺序
        int restoreZ = (lastAction.type == ActionType::FromStack) ? 50 : 10;
        _gameView->setCardZOrder(lastAction.movedCardId, restoreZ);

        // 更新顶部卡牌显示
        if (lastAction.prevTopCardId != -1) {
            _gameView->updateTopCard(lastAction.prevTopCardId);
        }
        else {
            // 没有顶部卡牌时显示提示文字
            auto label = _gameView->getTopCardLabel();
            if (label) label->setString("Top: None");
        }
    }
}
/**
 * 根据卡牌ID查找卡牌数据
 * @param cardId 卡牌唯一标识
 * @return 卡牌模型指针，找不到时返回nullptr
 */
CardModel* GameController::getCardModelById(int cardId)
{
    for (auto& card : _gameModel->playFieldCards) {
        if (card.cardId == cardId) return &card;
    }
    for (auto& card : _gameModel->stackCards) {
        if (card.cardId == cardId) return &card;
    }
    return nullptr;
}
/**
 * 检查两张卡牌是否匹配
 * @param faceA 第一张卡牌的牌面数字
 * @param faceB 第二张卡牌的牌面数字
 * @return 匹配返回true（数字相差1），否则返回false
 */
bool GameController::isMatch(int faceA, int faceB)
{
    int diff = std::abs(faceA - faceB);
    return (diff == 1);
}