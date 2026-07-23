#include "poollab/commands/QuickInfoCommand.h"

#include "poollab/parsers/QuickInfoParser.h"
#include "poollab/protocol/PoolLabCommandDef.h"
#include "poollab/protocol/PoolLabResponse.h"

namespace poollab
{

QuickInfoCommand::QuickInfoCommand(PoolLabProtocol &protocol) :
    protocol_(protocol)
{
}

void QuickInfoCommand::buildRequest(uint8_t (&request)[kRequestLength])
{
    request[0] = command_definitions::GetQuickInfo.commandId;
}

PoolLabError QuickInfoCommand::execute(PoolLabQuickInfo &outInfo)
{
    uint8_t request[kRequestLength] = {0};
    buildRequest(request);

    PoolLabProtocolResponse response;

    PoolLabError error = protocol_.execute(
        command_definitions::GetQuickInfo,
        request,
        sizeof(request),
        response,
        PoolLabQuickInfo::kPayloadLength
    );

    if (error != PoolLabError::Ok)
    {
        outInfo.clear();
        return error;
    }

    error = QuickInfoParser::parse(
        response.payload,
        response.payloadLength,
        outInfo
    );

    if (error != PoolLabError::Ok)
    {
        outInfo.clear();
        return error;
    }

    return PoolLabError::Ok;
}

} // namespace poollab
