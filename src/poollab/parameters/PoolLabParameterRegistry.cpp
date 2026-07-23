#include "poollab/parameters/PoolLabParameterRegistry.h"

#include <string.h>

#include "poollab/parameters/PoolLabParameterData.h"

namespace poollab
{

size_t PoolLabParameterRegistry::getCount()
{
    return parameter_data::kPoolLabParameterCount;
}

const PoolLabParameter *PoolLabParameterRegistry::getByIndex(size_t index)
{
    if (index >= parameter_data::kPoolLabParameterCount)
    {
        return nullptr;
    }

    return &parameter_data::kPoolLabParameterTable[index];
}

const PoolLabParameter *PoolLabParameterRegistry::findById(uint16_t id)
{
    for (size_t i = 0; i < parameter_data::kPoolLabParameterCount; ++i)
    {
        const PoolLabParameter &parameter = parameter_data::kPoolLabParameterTable[i];
        if (parameter.id == id)
        {
            return &parameter;
        }
    }

    return nullptr;
}

const PoolLabParameter *PoolLabParameterRegistry::findByShortName(const char *shortName)
{
    if (shortName == nullptr || shortName[0] == '\0')
    {
        return nullptr;
    }

    const PoolLabParameter *match = nullptr;

    for (size_t i = 0; i < parameter_data::kPoolLabParameterCount; ++i)
    {
        const PoolLabParameter &parameter = parameter_data::kPoolLabParameterTable[i];
        if (stringsEqual(parameter.shortName, shortName))
        {
            if (match != nullptr)
            {
                return nullptr; // ambiguous
            }

            match = &parameter;
        }
    }

    return match;
}

const PoolLabParameter *PoolLabParameterRegistry::findByScenarioName(const char *scenarioName)
{
    if (scenarioName == nullptr || scenarioName[0] == '\0')
    {
        return nullptr;
    }

    const PoolLabParameter *match = nullptr;

    for (size_t i = 0; i < parameter_data::kPoolLabParameterCount; ++i)
    {
        const PoolLabParameter &parameter = parameter_data::kPoolLabParameterTable[i];
        if (stringsEqual(parameter.scenarioName, scenarioName))
        {
            if (match != nullptr)
            {
                return nullptr; // ambiguous
            }

            match = &parameter;
        }
    }

    return match;
}


bool PoolLabParameterRegistry::enrichMeasurement(
    const PoolLabMeasurement &measurement,
    PoolLabMeasurementInfo &outInfo
)
{
    outInfo.clear();

    if (!measurement.valid)
    {
        return false;
    }

    outInfo.measurement = measurement;
    outInfo.valid = true;

    const PoolLabParameter *parameter = findById(measurement.parameterId);
    if (parameter == nullptr)
    {
        outInfo.parameterKnown = false;
        return true;
    }

    outInfo.parameter = *parameter;
    outInfo.parameterKnown = true;
    return true;
}


bool PoolLabParameterRegistry::stringsEqual(const char *left, const char *right)
{
    if (left == nullptr || right == nullptr)
    {
        return false;
    }

    return strcmp(left, right) == 0;
}

} // namespace poollab
