#pragma once
#include "configs/models/LevelConfig.h"

class GameModel;

class GameModelFromLevelGenerator
{
public:
    /**
     * @brief 将静态关卡配置转换为运行时 GameModel
     * @param config 读取到的关卡配置
     * @return GameModel指针 (调用者负责 delete)
     */
    static GameModel* generate(const LevelConfig& config);
};