#pragma once
#include <stack>
#include "models/UndoModel.h"
/**
 * @brief 撤销管理器类
 *
 * 负责管理游戏中的撤销操作，记录每次卡牌移动的轨迹，
 * 并提供撤销功能，允许用户回退到之前的游戏状态。
 * 使用场景：在游戏过程中，当用户需要撤销之前的操作时使用。
 */
class UndoManager
{
public:
    void record(int id, const cocos2d::Vec2& from, const cocos2d::Vec2& to)
    {
        _undos.push({ id, from, to });
    }

    bool undo(UndoModel& out)
    {
        if (_undos.empty()) return false;
        out = _undos.top();
        _undos.pop();
        return true;
    }

private:
    std::stack<UndoModel> _undos;
};
