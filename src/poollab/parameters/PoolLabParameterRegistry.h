#pragma once

#include <stddef.h>
#include <stdint.h>

#include "poollab/models/PoolLabMeasurement.h"
#include "poollab/models/PoolLabMeasurementInfo.h"
#include "poollab/models/PoolLabParameter.h"

namespace poollab
{

class PoolLabParameterRegistry
{
public:
    static size_t getCount();

    static const PoolLabParameter *getByIndex(size_t index);
    static const PoolLabParameter *findById(uint16_t id);
	// Returns nullptr if no match exists OR if the name is ambiguous.
	static const PoolLabParameter *findByShortName(const char *shortName);
	// Returns nullptr if no match exists OR if the name is ambiguous.
	static const PoolLabParameter *findByScenarioName(const char *scenarioName);


    static bool enrichMeasurement(
        const PoolLabMeasurement &measurement,
        PoolLabMeasurementInfo &outInfo
    );

private:
    static bool stringsEqual(const char *left, const char *right);
};

} // namespace poollab
