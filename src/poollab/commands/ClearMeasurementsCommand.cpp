#include "poollab/commands/ClearMeasurementsCommand.h"

#include "poollab/protocol/PoolLabCommandDef.h"
#include "poollab/protocol/PoolLabResponse.h"

namespace poollab
{

ClearMeasurementsCommand::ClearMeasurementsCommand(PoolLabProtocol &protocol) :
    protocol_(protocol)
{
}

void ClearMeasurementsCommand::buildRequest(uint8_t (&request)[kRequestLength])
{
    request[0] = command_definitions::ClearMeasurements.commandId;
}

PoolLabError ClearMeasurementsCommand::execute()
{
    uint8_t request[kRequestLength] = {0};
    buildRequest(request);

    PoolLabProtocolResponse response;

    return protocol_.execute(
        command_definitions::ClearMeasurements,
        request,
        sizeof(request),
        response,
        0
    );
}

} // namespace poollab
