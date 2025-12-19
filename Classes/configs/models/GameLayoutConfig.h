#pragma once
/**
 * @brief 游戏布局配置命名空间
 *
 * 存储游戏场景的基础布局参数，包括设计分辨率、游戏区和堆叠区的尺寸及位置信息。
 * 提供全局访问的布局常量，用于统一游戏界面元素的尺寸和位置计算。
 */
namespace GameLayoutConfig
{
    // 设计分辨率
    constexpr float kDesignWidth = 1080.0f;
    constexpr float kDesignHeight = 2080.0f;

    constexpr float kPlayFieldHeight = 1500.0f;  // 主牌区高度
    constexpr float kStackHeight = 580.0f;       // 手牌区高度

    // 区域起始 Y 坐标
    constexpr float kStackStartY = 0.0f;                    // 手牌区从底部 0 开始
    constexpr float kPlayFieldStartY = 290.0f;       // 主牌区从 580 开始
}