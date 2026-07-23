#pragma once

#include <stddef.h>
#include <stdint.h>

#include "poollab/PoolLabError.h"
#include "poollab/models/PoolLabMeasurement.h"
#include "poollab/models/PoolLabMeasurementInfo.h"
#include "poollab/models/PoolLabParameter.h"

namespace poollab
{

class ParameterParser
{
public:
    static PoolLabError parseById(
        uint16_t parameterId,
        PoolLabParameter &outParameter
    );

    static PoolLabError parseByShortName(
        const char *shortName,
        PoolLabParameter &outParameter
    );

    static PoolLabError parseByScenarioName(
        const char *scenarioName,
        PoolLabParameter &outParameter
    );

    static PoolLabError enrichMeasurement(
        const PoolLabMeasurement &measurement,
        PoolLabMeasurementInfo &outInfo
    );

private:
    static PoolLabError copyParameter(
        const PoolLabParameter *source,
        PoolLabParameter &outParameter
    );
};

} // namespace poollab
