#include "configs/loaders/LevelConfigLoader.h"
#include "cocos2d.h"
#include "json/document.h"
#include "json/rapidjson.h"

USING_NS_CC;
/**
 * @class LevelConfigLoader
 * @brief 关卡配置加载器
 * @details 负责从JSON文件中加载指定关卡的配置数据，包括游戏区域和牌堆的卡牌配置信息。
 *          使用场景：游戏初始化关卡时，通过此类加载对应关卡的卡牌布局、卡牌类型等配置数据。
 */
std::string LevelConfigLoader::getLevelPath(int levelId)
{
    return StringUtils::format("configs/level_%d.json", levelId);
}
/**
    * @brief 加载指定关卡的配置数据
    * @param levelId 关卡ID，指定要加载的关卡
    * @return 包含关卡配置信息的LevelConfig对象，若加载失败则返回空配置
    * @details 从对应JSON文件中解析游戏区域(Playfield)和牌堆(Stack)的卡牌数据，
    *          包括卡牌的花色、点数和位置信息(仅游戏区域卡牌有位置)。
    *          若文件不存在或JSON解析错误，会输出错误日志并返回空配置。
    */
LevelConfig LevelConfigLoader::load(int levelId)
{
    LevelConfig config;

    std::string path = getLevelPath(levelId);
    std::string jsonStr = FileUtils::getInstance()->getStringFromFile(path);

    if (jsonStr.empty())
    {
        CCLOG("Error: Level config file not found at %s", path.c_str());
        return config;
    }

    rapidjson::Document doc;
    doc.Parse(jsonStr.c_str());

    if (doc.HasParseError())
    {
        CCLOG("Error: Json parse error %d", doc.GetParseError());
        return config;
    }

    // ---------- Playfield (主牌区) ----------
    if (doc.HasMember("Playfield") && doc["Playfield"].IsArray())
    {
        const rapidjson::Value& arr = doc["Playfield"];
        for (rapidjson::SizeType i = 0; i < arr.Size(); i++)
        {
            const rapidjson::Value& v = arr[i];
            LevelCardConfig card;
            card.face = (CardFaceType)v["CardFace"].GetInt();
            card.suit = (CardSuitType)v["CardSuit"].GetInt();

            // 读取卡牌位置信息
            if (v.HasMember("Position")) {
                card.position = Vec2(
                    v["Position"]["x"].GetFloat(),
                    v["Position"]["y"].GetFloat()
                );
            }
            else {
                card.position = Vec2::ZERO;
            }

            config.playField.push_back(card);
        }
    }

    // ---------- Stack (堆牌区) ----------
    if (doc.HasMember("Stack") && doc["Stack"].IsArray())
    {
        const rapidjson::Value& arr = doc["Stack"];
        for (rapidjson::SizeType i = 0; i < arr.Size(); i++)
        {
            const rapidjson::Value& v = arr[i];
            LevelCardConfig card;
            card.face = (CardFaceType)v["CardFace"].GetInt();
            card.suit = (CardSuitType)v["CardSuit"].GetInt();
            // 牌堆卡牌初始位置不需要在配置中指定，使用默认值
            card.position = Vec2::ZERO;

            config.stack.push_back(card);
        }
    }

    return config;
}