#pragma once

#include <stdint.h>

namespace poollab
{

struct PoolLabParameter
{
    bool valid;
    uint16_t id;
    uint16_t groupId;
    uint16_t scenarioId;

    const char *categoryName;
    const char *scenarioName;
    const char *scenarioDisplayName;

    const char *longName;
    const char *shortName;
    const char *unit;
    const char *reagentType;

    float limitMin;
    float limitMax;
    float resolution;

    constexpr PoolLabParameter(
        bool valid_ = false,
        uint16_t id_ = 0,
        uint16_t groupId_ = 0,
        uint16_t scenarioId_ = 0,
        const char *categoryName_ = "",
        const char *scenarioName_ = "",
        const char *scenarioDisplayName_ = "",
        const char *longName_ = "",
        const char *shortName_ = "",
        const char *unit_ = "",
        const char *reagentType_ = "",
        float limitMin_ = 0.0f,
        float limitMax_ = 0.0f,
        float resolution_ = 0.0f
    ) :
        valid(valid_),
        id(id_),
        groupId(groupId_),
        scenarioId(scenarioId_),
        categoryName(categoryName_),
        scenarioName(scenarioName_),
        scenarioDisplayName(scenarioDisplayName_),
        longName(longName_),
        shortName(shortName_),
        unit(unit_),
        reagentType(reagentType_),
        limitMin(limitMin_),
        limitMax(limitMax_),
        resolution(resolution_)
    {
    }

    void clear()
    {
        valid = false;
        id = 0;
        groupId = 0;
        scenarioId = 0;
        categoryName = "";
        scenarioName = "";
        scenarioDisplayName = "";
        longName = "";
        shortName = "";
        unit = "";
        reagentType = "";
        limitMin = 0.0f;
        limitMax = 0.0f;
        resolution = 0.0f;
    }
};

} // namespace poollab
