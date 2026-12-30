// std
#include <filesystem>
#include <thread>

// deps
#include <catch2/catch_test_macros.hpp>

// sut
#include <suffer/core/os/OS.h>

TEST_CASE("core::os returns valid executable directory and sleeps accurately", "[core][os]")
{
    const auto exeDir = suffer::core::os::getExecutableDirectory();
    REQUIRE_FALSE(exeDir.empty());
    REQUIRE(std::filesystem::is_directory(exeDir));

    const double start = suffer::core::os::nowSeconds();
    const double target = start + 0.015;
    suffer::core::os::sleepUntil(target);
    const double end = suffer::core::os::nowSeconds();

    REQUIRE(end >= target);
    REQUIRE((end - target) < 0.010);
}

TEST_CASE("core::os reports logical cores and sets thread name safely", "[core][os]")
{
    CHECK(suffer::core::os::getLogicalCoreCount() >= 1u);

    std::thread worker([]()
        {
            suffer::core::os::setCurrentThreadName("SufferWorker0");
            suffer::core::os::setCurrentThreadName("VeryLongThreadNameExceedingLinux15CharLimit");
            suffer::core::os::setCurrentThreadName("");
        });
    worker.join();
}
