// decl
#include <suffer/core/os/OS.h>

// std
#include <filesystem>
#include <string>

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
    constexpr double SpinMarginSeconds = 0.0015;

    double remaining = targetSeconds - nowSeconds();
    if (remaining <= 0.0)
    {
        return;
    }

    if (remaining > SpinMarginSeconds)
    {
        thread_local ThreadLocalWaitableTimer timer{};

        while (remaining > SpinMarginSeconds)
        {
            const double sleepSeconds = remaining - SpinMarginSeconds;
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
