#pragma once
#include "configs/models/LevelConfig.h"
#include <string>
/**
 * @brief 关卡配置加载器
 *
 * 负责从JSON文件中加载指定关卡的配置数据，包括游戏区和堆叠区的卡牌配置。
 * 提供静态方法通过关卡ID加载对应的配置信息，内部处理文件路径拼接和JSON解析。
 * 使用场景：游戏初始化时加载特定关卡的卡牌布局和数据。
 */
class LevelConfigLoader
{
public:
    // 通过关卡 ID 加载配置
    static LevelConfig load(int levelId);

private:
    // 根据关卡 ID 拼接文件路径
    static std::string getLevelPath(int levelId);
};