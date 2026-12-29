// deps
#include <catch2/catch_approx.hpp>
#include <catch2/catch_test_macros.hpp>
#include <suffer/core/math/Math.h>

using Catch::Approx;
namespace math = suffer::math;

TEST_CASE("Math angle conversion and right-handed basis", "[core][Math]")
{
    CHECK(math::toRadians(180.0f) == Approx(math::Pi).margin(1e-5f));
    CHECK(math::toDegrees(math::HalfPi) == Approx(90.0f).margin(1e-4f));

    const math::vec cross = math::vec3Cross(math::Right, math::Up);
    const math::vec negForward = math::vecNegate(math::Forward);
    CHECK(math::vecGetX(cross) == Approx(math::vecGetX(negForward)).margin(1e-5f));
    CHECK(math::vecGetY(cross) == Approx(math::vecGetY(negForward)).margin(1e-5f));
    CHECK(math::vecGetZ(cross) == Approx(math::vecGetZ(negForward)).margin(1e-5f));

    CHECK(math::matIsIdentity(math::loadFloat4x4(&math::Identity4x4)));
}

TEST_CASE("matPerspectiveReversedZForRH maps near to 1 and far to 0", "[core][Math]")
{
    constexpr float nearZ = 0.1f;
    constexpr float farZ = 100.0f;
    const math::mat proj = math::matPerspectiveReversedZForRH(math::toRadians(60.0f), 16.0f / 9.0f, nearZ, farZ);

    const math::vec nearNdc = math::vec3TransformCoord(math::vecSet(0.0f, 0.0f, -nearZ, 1.0f), proj);
    const math::vec farNdc = math::vec3TransformCoord(math::vecSet(0.0f, 0.0f, -farZ, 1.0f), proj);
    const math::vec midNdc = math::vec3TransformCoord(math::vecSet(0.0f, 0.0f, -10.0f, 1.0f), proj);

    CHECK(math::vecGetZ(nearNdc) == Approx(1.0f).margin(1e-5f));
    CHECK(math::vecGetZ(farNdc) == Approx(0.0f).margin(1e-5f));
    CHECK(math::vecGetZ(midNdc) > 0.0f);
    CHECK(math::vecGetZ(midNdc) < 1.0f);
}

TEST_CASE("matPerspectiveInfiniteReversedZForRH maps near to 1 and infinity toward 0", "[core][Math]")
{
    constexpr float nearZ = 0.5f;
    const math::mat proj = math::matPerspectiveInfiniteReversedZForRH(math::toRadians(60.0f), 16.0f / 9.0f, nearZ);

    const math::vec nearNdc = math::vec3TransformCoord(math::vecSet(0.0f, 0.0f, -nearZ, 1.0f), proj);
    const math::vec tenNearNdc = math::vec3TransformCoord(math::vecSet(0.0f, 0.0f, -nearZ * 10.0f, 1.0f), proj);
    const math::vec veryFarNdc = math::vec3TransformCoord(math::vecSet(0.0f, 0.0f, -1.0e6f, 1.0f), proj);

    CHECK(math::vecGetZ(nearNdc) == Approx(1.0f).margin(1e-5f));
    CHECK(math::vecGetZ(tenNearNdc) == Approx(0.1f).margin(1e-5f));
    CHECK(math::vecGetZ(veryFarNdc) > 0.0f);
    CHECK(math::vecGetZ(veryFarNdc) < 1e-4f);
}

TEST_CASE("matOrthographicReversedZRH maps near to 1, mid to 0.5 and far to 0", "[core][Math]")
{
    constexpr float nearZ = 1.0f;
    constexpr float farZ = 51.0f;
    const math::mat proj = math::matOrthographicReversedZRH(16.0f, 9.0f, nearZ, farZ);

    const math::vec nearNdc = math::vec3TransformCoord(math::vecSet(0.0f, 0.0f, -nearZ, 1.0f), proj);
    const math::vec midNdc = math::vec3TransformCoord(math::vecSet(0.0f, 0.0f, -(nearZ + farZ) * 0.5f, 1.0f), proj);
    const math::vec farNdc = math::vec3TransformCoord(math::vecSet(0.0f, 0.0f, -farZ, 1.0f), proj);

    CHECK(math::vecGetZ(nearNdc) == Approx(1.0f).margin(1e-5f));
    CHECK(math::vecGetZ(midNdc) == Approx(0.5f).margin(1e-5f));
    CHECK(math::vecGetZ(farNdc) == Approx(0.0f).margin(1e-5f));
}
