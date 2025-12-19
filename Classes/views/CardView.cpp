#include "views/CardView.h"
#include "configs/models/CardResConfig.h" 
USING_NS_CC;
/**
 * @brief 创建卡牌视图的静态工厂方法
 *
 * 使用指定的卡牌属性和位置创建卡牌视图实例
 * 注意：创建的卡牌视图会自动添加到自动释放池
 */
CardView* CardView::create(int cardId, CardFaceType face, CardSuitType suit, const cocos2d::Vec2& position)
{
    CardView* ret = new (std::nothrow) CardView();
    if (ret && ret->init(cardId, face, suit, position))
    {
        ret->autorelease();
        return ret;
    }
    CC_SAFE_DELETE(ret);
    return nullptr;
}
/**
 * @brief 初始化卡牌视图
 *
 * 创建卡牌的视觉元素，包括背景、面值、花色等，
 * 并设置触摸交互
 */
bool CardView::init(int cardId, CardFaceType face, CardSuitType suit, const cocos2d::Vec2& position)
{
    if (!Node::init()) return false;

    _cardId = cardId;
    _face = face;
    _suit = suit;
    this->setPosition(position);

    // 卡牌背景
    auto bgSprite = Sprite::create("res/card_general.png");
    if (!bgSprite) {
        CCLOG("Error: Failed to load res/card_general.png");
        auto colorLayer = LayerColor::create(Color4B::WHITE, 100, 140);
        colorLayer->setPosition(-50, -70);
        this->addChild(colorLayer);
    }
    else {
        bgSprite->setAnchorPoint(Vec2(0.5, 0.5));
        this->addChild(bgSprite);

        Size bgSize = bgSprite->getContentSize();

        //大花色数字图标：底部中央
        std::string bigNumTexture = CardResConfig::getFaceTexture(face, suit, true);
        auto bigNum = Sprite::create(bigNumTexture);
        if (bigNum) {
            bigNum->setAnchorPoint(Vec2(0.5, 0));
            bigNum->setPosition(Vec2(0, -bgSize.height / 2 + 25)); 
            this->addChild(bigNum);
        }

        // 小号点数：左上
        std::string smallNumTexture = CardResConfig::getFaceTexture(face, suit, false);
        auto smallNum = Sprite::create(smallNumTexture);
        if (smallNum) {
            smallNum->setAnchorPoint(Vec2(0, 1));
            smallNum->setPosition(Vec2(-bgSize.width / 2 + 18, bgSize.height / 2 - 18));
            this->addChild(smallNum);
        }

        //花色图标：右上
        std::string suitTexture = CardResConfig::getSuitTexture(suit);
        auto suitIcon = Sprite::create(suitTexture);
        if (suitIcon) {
            suitIcon->setAnchorPoint(Vec2(1, 1));
            suitIcon->setPosition(Vec2(bgSize.width / 2 - 18, bgSize.height / 2 - 18));
            this->addChild(suitIcon);
        }
    }

    initTouch();
    return true;
}
/**
 * @brief 初始化触摸交互
 *
 * 设置卡牌的触摸事件监听器，处理用户点击操作
 */
void CardView::initTouch()
{
    auto listener = EventListenerTouchOneByOne::create();
    listener->setSwallowTouches(true);

    listener->onTouchBegan = [this](Touch* touch, Event* event) {
        auto target = static_cast<Node*>(event->getCurrentTarget());
        Vec2 locationInNode = target->convertToNodeSpace(touch->getLocation());
        Size s = Size(100, 140); 

        if (auto bg = dynamic_cast<Sprite*>(target->getChildren().at(0))) {
            s = bg->getContentSize();
        }

        Rect rect = Rect(-s.width / 2, -s.height / 2, s.width, s.height);

        if (rect.containsPoint(locationInNode))
        {
            return true;
        }
        return false;
        };
    // 触摸结束时触发点击回调
    listener->onTouchEnded = [this](Touch* touch, Event* event) {
        if (_clickCallback) {
            _clickCallback(_cardId);
        }
        };

    _eventDispatcher->addEventListenerWithSceneGraphPriority(listener, this);
}

void CardView::setClickCallback(std::function<void(int)> callback)
{
    _clickCallback = callback;
}

void CardView::showFront() { /* 实现翻到正面动画 */ }
void CardView::showBack() { /* 实现翻到背面动画 */ }