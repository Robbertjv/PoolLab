#pragma once

#include <stddef.h>
#include <stdint.h>

#include "poollab/PoolLabError.h"
#include "poollab/models/PoolLabQuickInfo.h"
#include "poollab/protocol/PoolLabProtocol.h"

namespace poollab
{

class QuickInfoCommand
{
public:
    static constexpr size_t kRequestLength = 1;

    explicit QuickInfoCommand(PoolLabProtocol &protocol);

    static void buildRequest(uint8_t (&request)[kRequestLength]);

    PoolLabError execute(PoolLabQuickInfo &outInfo);

private:
    PoolLabProtocol &protocol_;
};

} // namespace poollab
