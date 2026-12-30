#pragma once

// std
#include <cstdint>
#include <filesystem>
#include <string_view>

namespace suffer::core::os {

[[nodiscard]] std::uint32_t getLogicalCoreCount() noexcept;
void setCurrentThreadName(std::string_view name) noexcept;

[[nodiscard]] std::filesystem::path getExecutableDirectory();

[[nodiscard]] double nowSeconds() noexcept;

void sleepUntil(double targetSeconds) noexcept;

}
