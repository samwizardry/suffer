#pragma once

// deps
#include <suffer/core/Log.h>

namespace suffer::client {

inline constexpr suffer::core::LogCategory ClientLogCategory{ .name = "Client" };
inline constexpr suffer::core::LogCategory ClientHostLogCategory{ .name = "ClientHost" };

}
