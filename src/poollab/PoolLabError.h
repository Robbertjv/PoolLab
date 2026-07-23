#pragma once

namespace poollab
{

enum class PoolLabError
{
    Ok = 0,
    NotInitialized,
    NotConnected,
    InvalidArgument,
    Timeout,
    InvalidLength,
    InvalidResponse,
    DeviceBusy,
    BLEError,
    ProtocolError,
    UnsupportedCommand,
    ParseError,
    BufferTooSmall
};

inline bool isOk(PoolLabError error)
{
    return error == PoolLabError::Ok;
}

inline const char *toString(PoolLabError error)
{
    switch (error)
    {
        case PoolLabError::Ok:
            return "Ok";
        case PoolLabError::NotInitialized:
            return "NotInitialized";
        case PoolLabError::NotConnected:
            return "NotConnected";
        case PoolLabError::InvalidArgument:
            return "InvalidArgument";
        case PoolLabError::Timeout:
            return "Timeout";
        case PoolLabError::InvalidLength:
            return "InvalidLength";
        case PoolLabError::InvalidResponse:
            return "InvalidResponse";
        case PoolLabError::DeviceBusy:
            return "DeviceBusy";
        case PoolLabError::BLEError:
            return "BLEError";
        case PoolLabError::ProtocolError:
            return "ProtocolError";
        case PoolLabError::UnsupportedCommand:
            return "UnsupportedCommand";
        case PoolLabError::ParseError:
            return "ParseError";
        case PoolLabError::BufferTooSmall:
            return "BufferTooSmall";
        default:
            return "UnknownError";
    }
}

} // namespace poollab
