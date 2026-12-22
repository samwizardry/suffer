#pragma once

// deps
#include <DirectXMath.h>

namespace suffer::math {

//------------------------------------------------------------------------------
// Storage types
//------------------------------------------------------------------------------

using float2 = DirectX::XMFLOAT2;
using float3 = DirectX::XMFLOAT3;
using float4 = DirectX::XMFLOAT4;

using float2a = DirectX::XMFLOAT2A;
using float3a = DirectX::XMFLOAT3A;
using float4a = DirectX::XMFLOAT4A;

using int2 = DirectX::XMINT2;
using int3 = DirectX::XMINT3;
using int4 = DirectX::XMINT4;

using uint2 = DirectX::XMUINT2;
using uint3 = DirectX::XMUINT3;
using uint4 = DirectX::XMUINT4;

using float3x3 = DirectX::XMFLOAT3X3;
using float3x4 = DirectX::XMFLOAT3X4;
using float3x4a = DirectX::XMFLOAT3X4A;
using float4x3 = DirectX::XMFLOAT4X3;
using float4x3a = DirectX::XMFLOAT4X3A;
using float4x4 = DirectX::XMFLOAT4X4;
using float4x4a = DirectX::XMFLOAT4X4A;

//------------------------------------------------------------------------------
// SIMD constants
//------------------------------------------------------------------------------

using vecf32 = DirectX::XMVECTORF32;
using veci32 = DirectX::XMVECTORI32;
using vecu8 = DirectX::XMVECTORU8;
using vecu32 = DirectX::XMVECTORU32;

//------------------------------------------------------------------------------
// SIMD compute types
//------------------------------------------------------------------------------

using vec = DirectX::XMVECTOR;
using mat = DirectX::XMMATRIX;

//------------------------------------------------------------------------------
// Calling convention aliases
//------------------------------------------------------------------------------

using fvec = DirectX::FXMVECTOR;
using gvec = DirectX::GXMVECTOR;
using hvec = DirectX::HXMVECTOR;
using cvec = DirectX::CXMVECTOR;
using fmat = DirectX::FXMMATRIX;
using cmat = DirectX::CXMMATRIX;

//------------------------------------------------------------------------------
// Constants
//------------------------------------------------------------------------------

inline constexpr float Pi = DirectX::XM_PI;
inline constexpr float TwoPi = DirectX::XM_2PI;
inline constexpr float InvPi = DirectX::XM_1DIVPI;
inline constexpr float InvTwoPi = DirectX::XM_1DIV2PI;
inline constexpr float HalfPi = DirectX::XM_PIDIV2;
inline constexpr float QuartPi = DirectX::XM_PIDIV4;

inline constexpr vecf32 Right = { { { 1.0f, 0.0f, 0.0f, 0.0f } } };
inline constexpr vecf32 Up = { { { 0.0f, 1.0f, 0.0f, 0.0f } } };
inline constexpr vecf32 Forward = { { { 0.0f, 0.0f, -1.0f, 0.0f } } };

inline constexpr vecf32 IdentityR0 = { { { 1.0f, 0.0f, 0.0f, 0.0f } } };
inline constexpr vecf32 IdentityR1 = { { { 0.0f, 1.0f, 0.0f, 0.0f } } };
inline constexpr vecf32 IdentityR2 = { { { 0.0f, 0.0f, 1.0f, 0.0f } } };
inline constexpr vecf32 IdentityR3 = { { { 0.0f, 0.0f, 0.0f, 1.0f } } };

//------------------------------------------------------------------------------
// Helpers
//------------------------------------------------------------------------------

constexpr float toRadians(float degrees) noexcept { return degrees * (Pi / 180.0f); }
constexpr float toDegrees(float radians) noexcept { return radians * (180.0f / Pi); }

//------------------------------------------------------------------------------
// Matrix
//------------------------------------------------------------------------------

inline mat XM_CALLCONV matPerspectiveReversedZForRH(float fovAngleY, float aspectRatio, float nearZ, float farZ) noexcept
{
    return DirectX::XMMatrixPerspectiveFovRH(fovAngleY, aspectRatio, farZ, nearZ); // NOLINT(readability-suspicious-call-argument)
}

inline mat XM_CALLCONV matPerspectiveInfiniteReversedZForRH(float fovY, float aspectRatio, float nearZ) noexcept
{
    float sinFov = 0.0f;
    float cosFov = 0.0f;
    DirectX::XMScalarSinCos(&sinFov, &cosFov, 0.5f * fovY);

    const float height = cosFov / sinFov;
    const float width = height / aspectRatio;

    return DirectX::XMMatrixSet(
        width, 0.0f, 0.0f, 0.0f,
        0.0f, height, 0.0f, 0.0f,
        0.0f, 0.0f, 0.0f, -1.0f,
        0.0f, 0.0f, nearZ, 0.0f
    );
}

inline mat XM_CALLCONV matOrthographicReversedZRH(float viewWidth, float viewHeight, float nearZ, float farZ) noexcept
{
    return DirectX::XMMatrixOrthographicRH(viewWidth, viewHeight, farZ, nearZ); // NOLINT(readability-suspicious-call-argument)
}

}
