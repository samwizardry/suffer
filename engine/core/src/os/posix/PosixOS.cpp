// decl
#include <suffer/core/os/OS.h>

// std
#include <time.h>
#include <cerrno>
#include <cmath>
#include <cstddef>
#include <filesystem>
#include <string>

// deps
#include <unistd.h>

namespace suffer::core::os {

std::filesystem::path getExecutableDirectory()
{
    std::string buffer(256, '\0');

    for (;;)
    {
        const ssize_t length = ::readlink("/proc/self/exe", buffer.data(), buffer.size());
        if (length < 0)
        {
            return {};
        }

        if (static_cast<std::size_t>(length) < buffer.size())
        {
            buffer.resize(static_cast<std::size_t>(length));
            return std::filesystem::path{ buffer }.parent_path();
        }

        buffer.resize(buffer.size() * 2);
    }
}

double nowSeconds() noexcept
{
    timespec ts{};
    ::clock_gettime(CLOCK_MONOTONIC, &ts);
    return static_cast<double>(ts.tv_sec) + static_cast<double>(ts.tv_nsec) * 1e-9;
}

void sleepUntil(double targetSeconds) noexcept
{
    if (targetSeconds <= nowSeconds())
    {
        return;
    }

    const double wholeSeconds = std::floor(targetSeconds);
    timespec ts{};
    ts.tv_sec = static_cast<time_t>(wholeSeconds);
    ts.tv_nsec = static_cast<long>((targetSeconds - wholeSeconds) * 1'000'000'000.0);

    if (ts.tv_nsec >= 1'000'000'000L)
    {
        ts.tv_sec += 1;
        ts.tv_nsec -= 1'000'000'000L;
    }

    while (::clock_nanosleep(CLOCK_MONOTONIC, TIMER_ABSTIME, &ts, nullptr) == EINTR)
    {
    }
}

}
