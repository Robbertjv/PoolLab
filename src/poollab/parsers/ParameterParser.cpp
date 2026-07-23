#include "poollab/parsers/ParameterParser.h"

#include "poollab/parameters/PoolLabParameterRegistry.h"

namespace poollab
{

PoolLabError ParameterParser::parseById(
    uint16_t parameterId,
    PoolLabParameter &outParameter
)
{
    return copyParameter(
        PoolLabParameterRegistry::findById(parameterId),
        outParameter
    );
}

PoolLabError ParameterParser::parseByShortName(
    const char *shortName,
    PoolLabParameter &outParameter
)
{
    return copyParameter(
        PoolLabParameterRegistry::findByShortName(shortName),
        outParameter
    );
}

PoolLabError ParameterParser::parseByScenarioName(
    const char *scenarioName,
    PoolLabParameter &outParameter
)
{
    return copyParameter(
        PoolLabParameterRegistry::findByScenarioName(scenarioName),
        outParameter
    );
}

PoolLabError ParameterParser::enrichMeasurement(
    const PoolLabMeasurement &measurement,
    PoolLabMeasurementInfo &outInfo
)
{
    return PoolLabParameterRegistry::enrichMeasurement(measurement, outInfo)
        ? PoolLabError::Ok
        : PoolLabError::ParseError;
}


PoolLabError ParameterParser::copyParameter(
    const PoolLabParameter *source,
    PoolLabParameter &outParameter
)
{
    outParameter.clear();

    if (source == nullptr)
    {
        return PoolLabError::ParseError;
    }

    outParameter = *source;
    return PoolLabError::Ok;
}

} // namespace poollab
