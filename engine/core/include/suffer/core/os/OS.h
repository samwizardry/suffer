#pragma once

// std
#include <filesystem>

namespace suffer::core::os {

[[nodiscard]] std::filesystem::path getExecutableDirectory();

[[nodiscard]] double nowSeconds() noexcept;

void sleepUntil(double targetSeconds) noexcept;

}
