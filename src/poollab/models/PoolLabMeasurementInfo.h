#pragma once

#include "poollab/models/PoolLabMeasurement.h"
#include "poollab/models/PoolLabParameter.h"

namespace poollab
{

struct PoolLabMeasurementInfo
{
    bool valid = false;
    bool parameterKnown = false;

    PoolLabMeasurement measurement;
    PoolLabParameter parameter;

    void clear()
    {
        valid = false;
        parameterKnown = false;
        measurement.clear();
        parameter.clear();
    }
};

} // namespace poollab
