// decl
#include <suffer/core/CommandLineArgs.h>

// std
#include <algorithm>
#include <charconv>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <span>
#include <string>
#include <string_view>
#include <system_error>
#include <type_traits>
#include <utility>
#include <vector>

namespace suffer::core {

namespace {

template <typename T>
[[nodiscard]] std::optional<T> parseNumber(std::string_view text) noexcept
{
    if (text.empty())
    {
        return std::nullopt;
    }

    T value{};
    const auto [ptr, ec] = std::from_chars(text.data(), text.data() + text.size(), value);
    if (ec != std::errc{} || ptr != (text.data() + text.size()))
    {
        return std::nullopt;
    }

    if constexpr (std::is_floating_point_v<T>)
    {
        if (!std::isfinite(value))
        {
            return std::nullopt;
        }
    }

    return value;
}

}

const CommandLineArgs::Option* CommandLineArgs::findOption(std::string_view key) const noexcept
{
    const auto it = std::find_if(m_options.begin(), m_options.end(),
        [key](const Option& option) { return option.key == key; });

    return (it != m_options.end()) ? &(*it) : nullptr;
}

CommandLineArgs CommandLineArgs::parse(int argc, const char* const* argv)
{
    if (argc <= 0 || argv == nullptr)
    {
        return CommandLineArgs{};
    }

    std::vector<std::string_view> argViews;
    if (argc > 1)
    {
        argViews.reserve(static_cast<std::size_t>(argc - 1));
        for (int i = 1; i < argc; ++i)
        {
            if (argv[i] != nullptr)
            {
                argViews.emplace_back(argv[i]);
            }
        }
    }

    CommandLineArgs result = parse(argViews);
    if (argv[0] != nullptr)
    {
        result.m_programName = argv[0];
    }

    return result;
}

CommandLineArgs CommandLineArgs::parse(std::span<const std::string_view> args)
{
    CommandLineArgs result{};
    bool positionalOnly = false;

    for (const std::string_view arg : args)
    {
        if (positionalOnly)
        {
            result.m_positional.emplace_back(arg);
            continue;
        }

        if (arg == "--")
        {
            positionalOnly = true;
            continue;
        }

        if (arg.starts_with("--") && arg.size() > 2u)
        {
            const std::string_view stripped = arg.substr(2u);
            const std::size_t eqPos = stripped.find('=');

            const std::string_view key = (eqPos == std::string_view::npos) ? stripped : stripped.substr(0u, eqPos);
            if (key.empty())
            {
                result.m_positional.emplace_back(arg);
                continue;
            }

            std::optional<std::string> value = (eqPos == std::string_view::npos)
                ? std::nullopt
                : std::optional<std::string>{ std::string{ stripped.substr(eqPos + 1u) } };

            const auto it = std::find_if(result.m_options.begin(), result.m_options.end(),
                [key](const Option& option) { return option.key == key; });

            if (it != result.m_options.end())
            {
                it->value = std::move(value);
            }
            else
            {
                result.m_options.push_back(Option{
                    .key = std::string{ key },
                    .value = std::move(value)
                    });
            }

            continue;
        }

        result.m_positional.emplace_back(arg);
    }

    return result;
}

bool CommandLineArgs::hasFlag(std::string_view key) const noexcept
{
    return findOption(key) != nullptr;
}

std::optional<std::string_view> CommandLineArgs::getString(std::string_view key) const noexcept
{
    const Option* option = findOption(key);
    if (option == nullptr || !option->value.has_value())
    {
        return std::nullopt;
    }

    return std::string_view{ *option->value };
}

std::optional<std::int64_t> CommandLineArgs::getInt(std::string_view key) const noexcept
{
    const auto text = getString(key);
    return text.has_value() ? parseNumber<std::int64_t>(*text) : std::nullopt;
}

std::optional<std::uint64_t> CommandLineArgs::getUInt(std::string_view key) const noexcept
{
    const auto text = getString(key);
    return text.has_value() ? parseNumber<std::uint64_t>(*text) : std::nullopt;
}

std::optional<double> CommandLineArgs::getDouble(std::string_view key) const noexcept
{
    const auto text = getString(key);
    return text.has_value() ? parseNumber<double>(*text) : std::nullopt;
}

std::vector<std::string_view> CommandLineArgs::getUnknownOptions(std::span<const std::string_view> knownKeys) const
{
    std::vector<std::string_view> unknown;

    for (const Option& option : m_options)
    {
        const bool isKnown = std::find(knownKeys.begin(), knownKeys.end(), std::string_view{ option.key }) != knownKeys.end();
        if (!isKnown)
        {
            unknown.emplace_back(option.key);
        }
    }

    return unknown;
}

}
