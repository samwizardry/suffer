#pragma once

#include <DirectXMath.h>

namespace suffer::math {

// =======================================================================
// Storage types
// =======================================================================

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
using float4x3 = DirectX::XMFLOAT4X3;
using float4x4 = DirectX::XMFLOAT4X4;
using float4x4a = DirectX::XMFLOAT4X4A;

// =======================================================================
// SIMD compute types
// =======================================================================

using vec = DirectX::XMVECTOR;
using mat = DirectX::XMMATRIX;

// =======================================================================
// Calling convention aliases
// =======================================================================
// 
// У функции XM_CALLCONV есть 6 SIMD-регистров
// Обычные типы, float, int, bool, указатели, ссылки, float3& - 0 слотов, можно пропустить
//
// Вектор XMVECTOR занимает 1 слот:
// Слоты 1-3 - FXMVECTOR
// Слот 4 - GXMVECTOR
// Слот 5-6 - HXMVECTOR
// Слот 7+ - CXMVECTOR (передается по const&)
//
// Матрица XMMATRIX занимает 4 слота:
// Если до вызова занято 0, 1-2 слота - FXMMATRIX
// Если занятно 3+ слотов - CXMMATRIX (передается по const&)
//
// Если аргументов много и они разные, самое выгодное будет два вектора и матрица
// FXMVECTOR, FXMVECTOR, FXMMATRIX, далее в любом порядке CXMVECTOR, CXMMATRIX

// 1-3 аргумент
using fvec = DirectX::FXMVECTOR;
// 4-й аргумент
using gvec = DirectX::GXMVECTOR;
// 5–6 аргумент
using hvec = DirectX::HXMVECTOR;
// 7+ аргумент
using cvec = DirectX::CXMVECTOR;
// 1-я матрица
using fmat = DirectX::FXMMATRIX;
// 2+ матрица
using cmat = DirectX::CXMMATRIX;

// =======================================================================
// Constants & helpers
// =======================================================================
// 
// 3.141592654f
inline constexpr float Pi = DirectX::XM_PI;
// 6.283185307f
inline constexpr float TwoPi = DirectX::XM_2PI;
// 1.570796327f
inline constexpr float HalfPi = DirectX::XM_PIDIV2;
// 0.785398163f
inline constexpr float QuartPi = DirectX::XM_PIDIV4;
// 0.318309886f
inline constexpr float InvPi = DirectX::XM_1DIVPI;
// 0.159154943f
inline constexpr float InvTwoPi = DirectX::XM_1DIV2PI;

[[nodiscard]] constexpr float toRadians(float degrees) noexcept { return degrees * (Pi / 180.0f); }
[[nodiscard]] constexpr float toDegrees(float radians) noexcept { return radians * (180.0f / Pi); }

// =======================================================================
// Function aliases
// =======================================================================

[[nodiscard]] inline vec XM_CALLCONV load(const float2& v) noexcept { return DirectX::XMLoadFloat2(&v); }
[[nodiscard]] inline vec XM_CALLCONV load(const float3& v) noexcept { return DirectX::XMLoadFloat3(&v); }
[[nodiscard]] inline vec XM_CALLCONV load(const float4& v) noexcept { return DirectX::XMLoadFloat4(&v); }
[[nodiscard]] inline vec XM_CALLCONV load(const float2a& v) noexcept { return DirectX::XMLoadFloat2A(&v); }
[[nodiscard]] inline vec XM_CALLCONV load(const float3a& v) noexcept { return DirectX::XMLoadFloat3A(&v); }
[[nodiscard]] inline vec XM_CALLCONV load(const float4a& v) noexcept { return DirectX::XMLoadFloat4A(&v); }
[[nodiscard]] inline mat XM_CALLCONV load(const float4x4& m) noexcept { return DirectX::XMLoadFloat4x4(&m); }
[[nodiscard]] inline mat XM_CALLCONV load(const float4x4a& m) noexcept { return DirectX::XMLoadFloat4x4A(&m); }

inline void XM_CALLCONV store(float2& dst, fvec src) noexcept { DirectX::XMStoreFloat2(&dst, src); }
inline void XM_CALLCONV store(float3& dst, fvec src) noexcept { DirectX::XMStoreFloat3(&dst, src); }
inline void XM_CALLCONV store(float4& dst, fvec src) noexcept { DirectX::XMStoreFloat4(&dst, src); }
inline void XM_CALLCONV store(float2a& dst, fvec src) noexcept { DirectX::XMStoreFloat2A(&dst, src); }
inline void XM_CALLCONV store(float3a& dst, fvec src) noexcept { DirectX::XMStoreFloat3A(&dst, src); }
inline void XM_CALLCONV store(float4a& dst, fvec src) noexcept { DirectX::XMStoreFloat4A(&dst, src); }
inline void XM_CALLCONV store(float4x4& dst, fmat src) noexcept { DirectX::XMStoreFloat4x4(&dst, src); }
inline void XM_CALLCONV store(float4x4a& dst, fmat src) noexcept { DirectX::XMStoreFloat4x4A(&dst, src); }

[[nodiscard]] inline vec XM_CALLCONV set(float x, float y, float z, float w) noexcept { return DirectX::XMVectorSet(x, y, z, w); }

[[nodiscard]] inline float XM_CALLCONV getX(fvec a) noexcept { return DirectX::XMVectorGetX(a); }
[[nodiscard]] inline float XM_CALLCONV getY(fvec a) noexcept { return DirectX::XMVectorGetY(a); }
[[nodiscard]] inline float XM_CALLCONV getZ(fvec a) noexcept { return DirectX::XMVectorGetZ(a); }
[[nodiscard]] inline float XM_CALLCONV getW(fvec a) noexcept { return DirectX::XMVectorGetW(a); }

[[nodiscard]] inline vec XM_CALLCONV dot2(fvec a, fvec b) noexcept { return DirectX::XMVector2Dot(a, b); }
[[nodiscard]] inline vec XM_CALLCONV dot3(fvec a, fvec b) noexcept { return DirectX::XMVector3Dot(a, b); }
[[nodiscard]] inline vec XM_CALLCONV dot4(fvec a, fvec b) noexcept { return DirectX::XMVector4Dot(a, b); }

[[nodiscard]] inline vec XM_CALLCONV cross2(fvec a, fvec b) noexcept { return DirectX::XMVector2Cross(a, b); }
[[nodiscard]] inline vec XM_CALLCONV cross3(fvec a, fvec b) noexcept { return DirectX::XMVector3Cross(a, b); }
[[nodiscard]] inline vec XM_CALLCONV cross4(fvec a, fvec b, fvec c) noexcept { return DirectX::XMVector4Cross(a, b, c); }

[[nodiscard]] inline vec XM_CALLCONV normalize2(fvec v) noexcept { return DirectX::XMVector2Normalize(v); }
[[nodiscard]] inline vec XM_CALLCONV normalize3(fvec v) noexcept { return DirectX::XMVector3Normalize(v); }
[[nodiscard]] inline vec XM_CALLCONV normalize4(fvec v) noexcept { return DirectX::XMVector4Normalize(v); }

[[nodiscard]] inline mat XM_CALLCONV identity() noexcept { return DirectX::XMMatrixIdentity(); }

[[nodiscard]] inline mat XM_CALLCONV lookAt(fvec eye, fvec target, fvec up) noexcept { return DirectX::XMMatrixLookAtRH(eye, target, up); }

[[nodiscard]] inline mat XM_CALLCONV perspectiveReversedZ(float fovY, float aspectRatio, float nearZ, float farZ) noexcept
{
    return DirectX::XMMatrixPerspectiveFovRH(fovY, aspectRatio, farZ, nearZ);
}

[[nodiscard]] inline mat XM_CALLCONV perspectiveInfiniteReversedZ(float fovY, float aspectRatio, float nearZ) noexcept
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

}
