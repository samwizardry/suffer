#pragma once

// std
#include <cstdint>
#include <expected>
#include <string>
#include <string_view>
#include <utility>

namespace suffer::core {

enum class ErrorCode : std::uint8_t
{
    Ok = 0,
    InvalidArgument,
    NotFound,
    IoFailure,
    CorruptedData,
    OutOfMemory,
    Timeout,
    NotSupported
};

struct Error
{
    ErrorCode code{ ErrorCode::Ok };
    std::string message;
};

template <typename T, typename E = Error>
using Result = std::expected<T, E>;

[[nodiscard]] inline std::unexpected<Error> makeError(ErrorCode code, std::string message = {}) noexcept
{
    return std::unexpected<Error>{ Error{ .code = code, .message = std::move(message) } };
}

[[nodiscard]] constexpr std::string_view toString(ErrorCode code) noexcept
{
    switch (code)
    {
    case ErrorCode::Ok:              return "Ok";
    case ErrorCode::InvalidArgument: return "InvalidArgument";
    case ErrorCode::NotFound:        return "NotFound";
    case ErrorCode::IoFailure:       return "IoFailure";
    case ErrorCode::CorruptedData:   return "CorruptedData";
    case ErrorCode::OutOfMemory:     return "OutOfMemory";
    case ErrorCode::Timeout:         return "Timeout";
    case ErrorCode::NotSupported:    return "NotSupported";
    }

    return "Unknown";
}

}
