#pragma once

#include <stddef.h>
#include <stdint.h>

#include "poollab/PoolLabError.h"
#include "poollab/protocol/PoolLabProtocol.h"

namespace poollab
{

class ClearMeasurementsCommand
{
public:
    static constexpr size_t kRequestLength = 1;

    explicit ClearMeasurementsCommand(PoolLabProtocol &protocol);

    static void buildRequest(uint8_t (&request)[kRequestLength]);

    PoolLabError execute();

private:
    PoolLabProtocol &protocol_;
};

} // namespace poollab
