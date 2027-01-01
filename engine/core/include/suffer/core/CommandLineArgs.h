#pragma once

// std
#include <cstdint>
#include <optional>
#include <span>
#include <string>
#include <string_view>
#include <vector>

namespace suffer::core {

class CommandLineArgs
{
private:
    struct Option
    {
        std::string key;
        std::optional<std::string> value;
    };

private:
    std::string m_programName;
    std::vector<Option> m_options;
    std::vector<std::string> m_positional;

public:
    [[nodiscard]] static CommandLineArgs parse(int argc, const char* const* argv);
    [[nodiscard]] static CommandLineArgs parse(std::span<const std::string_view> args);

    ~CommandLineArgs() = default;
    CommandLineArgs(const CommandLineArgs&) = delete;
    CommandLineArgs& operator=(const CommandLineArgs&) = delete;
    CommandLineArgs(CommandLineArgs&&) noexcept = default;
    CommandLineArgs& operator=(CommandLineArgs&&) noexcept = default;

    [[nodiscard]] std::string_view programName() const noexcept { return m_programName; }

    // True if --key or --key=value was provided
    [[nodiscard]] bool hasFlag(std::string_view key) const noexcept;

    // Returns value only if provided via --key=value
    [[nodiscard]] std::optional<std::int64_t> getInt(std::string_view key) const noexcept;
    [[nodiscard]] std::optional<std::uint64_t> getUInt(std::string_view key) const noexcept;
    [[nodiscard]] std::optional<double> getDouble(std::string_view key) const noexcept;
    [[nodiscard]] std::optional<std::string_view> getString(std::string_view key) const noexcept;

    [[nodiscard]] std::span<const std::string> positional() const noexcept { return m_positional; }
    [[nodiscard]] std::vector<std::string_view> getUnknownOptions(std::span<const std::string_view> knownKeys) const;

private:
    CommandLineArgs() = default;

    [[nodiscard]] const Option* findOption(std::string_view key) const noexcept;
};

}
