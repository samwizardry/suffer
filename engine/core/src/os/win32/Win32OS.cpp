// decl
#include <suffer/core/os/OS.h>

// std
#include <cstdint>
#include <filesystem>
#include <string>
#include <string_view>
#include <thread>

// deps
#include <windows.h>

namespace suffer::core::os {

namespace {

struct ThreadLocalWaitableTimer
{
    HANDLE handle{ nullptr };

    ThreadLocalWaitableTimer() noexcept
    {
#ifdef CREATE_WAITABLE_TIMER_HIGH_RESOLUTION
        handle = CreateWaitableTimerExW(
            nullptr,
            nullptr,
            CREATE_WAITABLE_TIMER_HIGH_RESOLUTION,
            TIMER_ALL_ACCESS);
#endif
        if (handle == nullptr)
        {
            handle = CreateWaitableTimerW(nullptr, TRUE, nullptr);
        }
    }

    ~ThreadLocalWaitableTimer()
    {
        if (handle != nullptr)
        {
            CloseHandle(handle);
            handle = nullptr;
        }
    }

    ThreadLocalWaitableTimer(const ThreadLocalWaitableTimer&) = delete;
    ThreadLocalWaitableTimer& operator=(const ThreadLocalWaitableTimer&) = delete;
    ThreadLocalWaitableTimer(ThreadLocalWaitableTimer&&) = delete;
    ThreadLocalWaitableTimer& operator=(ThreadLocalWaitableTimer&&) = delete;
};

}

std::uint32_t getLogicalCoreCount() noexcept
{
    const unsigned int count = std::thread::hardware_concurrency();
    return count > 0u ? static_cast<std::uint32_t>(count) : 1u;
}

void setCurrentThreadName(std::string_view name) noexcept
{
    if (name.empty())
    {
        return;
    }

    const std::string_view clamped = name.substr(0, 127);
    wchar_t wideName[128]{};
    const int written = MultiByteToWideChar(
        CP_UTF8, 0, clamped.data(), static_cast<int>(clamped.size()), wideName, 127);
    if (written > 0)
    {
        wideName[written] = L'\0';
        (void)SetThreadDescription(GetCurrentThread(), wideName);
    }
}

std::filesystem::path getExecutableDirectory()
{
    std::wstring buffer(260, L'\0');

    for (;;)
    {
        const DWORD length = GetModuleFileNameW(nullptr, buffer.data(), static_cast<DWORD>(buffer.size()));
        if (length == 0)
        {
            return {};
        }

        if (length < buffer.size())
        {
            buffer.resize(length);
            return std::filesystem::path{ buffer }.parent_path();
        }

        buffer.resize(buffer.size() * 2);
    }
}

double nowSeconds() noexcept
{
    static const double invFrequency = []() noexcept -> double
        {
            LARGE_INTEGER freq{};
            QueryPerformanceFrequency(&freq);
            return freq.QuadPart > 0 ? (1.0 / static_cast<double>(freq.QuadPart)) : 0.0;
        }();

    LARGE_INTEGER counter{};
    QueryPerformanceCounter(&counter);
    return static_cast<double>(counter.QuadPart) * invFrequency;
}

void sleepUntil(double targetSeconds) noexcept
{
    constexpr double spinMarginSeconds = 0.0015;

    double remaining = targetSeconds - nowSeconds();
    if (remaining <= 0.0)
    {
        return;
    }

    if (remaining > spinMarginSeconds)
    {
        thread_local ThreadLocalWaitableTimer timer{};

        while (remaining > spinMarginSeconds)
        {
            const double sleepSeconds = remaining - spinMarginSeconds;
            if (timer.handle != nullptr)
            {
                LARGE_INTEGER dueTime{};
                dueTime.QuadPart = -static_cast<LONGLONG>(sleepSeconds * 10'000'000.0);
                if (SetWaitableTimer(timer.handle, &dueTime, 0, nullptr, nullptr, FALSE) != 0)
                {
                    WaitForSingleObject(timer.handle, INFINITE);
                }
                else
                {
                    break;
                }
            }
            else
            {
                const auto ms = static_cast<DWORD>(sleepSeconds * 1000.0);
                if (ms > 0)
                {
                    Sleep(ms);
                }
                else
                {
                    break;
                }
            }

            remaining = targetSeconds - nowSeconds();
        }
    }

    while (nowSeconds() < targetSeconds)
    {
        YieldProcessor();
    }
}

}
