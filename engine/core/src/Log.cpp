// declaration
#include "suffer/core/Log.h"

// third party
#include <fmt/core.h>
#include <fmt/format.h>

namespace suffer::core {

void Log::Message(double delta)
{
    fmt::print("delta {}\n", delta);
}

void Log::Info(std::string_view message)
{
    fmt::print("[suffer] {}\n", message);
    std::fflush(stdout);
}

}
