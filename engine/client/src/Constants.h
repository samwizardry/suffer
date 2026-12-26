#pragma once

#include <suffer/core/Log.h>

namespace suffer::client {

inline constexpr core::LogCategory ClientLogCategory{ .name = "Client" };
inline constexpr core::LogCategory ClientHostLogCategory{ .name = "ClientHost" };

} // namespace suffer::client
