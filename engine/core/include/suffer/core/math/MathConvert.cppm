module;

#include <DirectXMath.h>

export module suffer.math:convert;

import std;

import :types;

//NOLINTBEGIN(readability-identifier-naming)
export namespace suffer::math {

//-------------------------------------------------------------------------------------
// DirectXMathConvert.inl -- SIMD C++ Math library
//
// Copyright (c) Microsoft Corporation.
// Licensed under the MIT License.
//
// https://go.microsoft.com/fwlink/?LinkID=615560
//-------------------------------------------------------------------------------------

/****************************************************************************
 *
 * Data conversion
 *
 ****************************************************************************/

//------------------------------------------------------------------------------

// C4701: false positives

inline vec XM_CALLCONV convertVectorIntToFloat(fvec VInt, std::uint32_t DivExponent) noexcept
{
    return DirectX::XMConvertVectorIntToFloat(VInt, DivExponent);
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV convertVectorFloatToInt(fvec VFloat, std::uint32_t MulExponent) noexcept
{
    return DirectX::XMConvertVectorFloatToInt(VFloat, MulExponent);
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV convertVectorUIntToFloat(fvec VUInt, std::uint32_t DivExponent) noexcept
{
    return DirectX::XMConvertVectorUIntToFloat(VUInt, DivExponent);
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV convertVectorFloatToUInt(fvec VFloat, std::uint32_t MulExponent) noexcept
{
    return DirectX::XMConvertVectorFloatToUInt(VFloat, MulExponent);
}

/****************************************************************************
 *
 * Vector and matrix load operations
 *
 ****************************************************************************/

//------------------------------------------------------------------------------
inline vec XM_CALLCONV loadInt(const std::uint32_t* pSource) noexcept
{
    return DirectX::XMLoadInt(pSource);
}

//------------------------------------------------------------------------------
inline vec XM_CALLCONV loadFloat(const float* pSource) noexcept
{
    return DirectX::XMLoadFloat(pSource);
}

//------------------------------------------------------------------------------
inline vec XM_CALLCONV loadInt2(const std::uint32_t* pSource) noexcept
{
    return DirectX::XMLoadInt2(pSource);
}

//------------------------------------------------------------------------------
inline vec XM_CALLCONV loadInt2A(const std::uint32_t* pSource) noexcept
{
    return DirectX::XMLoadInt2A(pSource);
}

//------------------------------------------------------------------------------
inline vec XM_CALLCONV loadFloat2(const float2* pSource) noexcept
{
    return DirectX::XMLoadFloat2(pSource);
}

//------------------------------------------------------------------------------
inline vec XM_CALLCONV loadFloat2A(const float2a* pSource) noexcept
{
    return DirectX::XMLoadFloat2A(pSource);
}

//------------------------------------------------------------------------------
inline vec XM_CALLCONV loadSInt2(const int2* pSource) noexcept
{
    return DirectX::XMLoadSInt2(pSource);
}

//------------------------------------------------------------------------------
inline vec XM_CALLCONV loadUInt2(const uint2* pSource) noexcept
{
    return DirectX::XMLoadUInt2(pSource);
}

//------------------------------------------------------------------------------
inline vec XM_CALLCONV loadInt3(const std::uint32_t* pSource) noexcept
{
    return DirectX::XMLoadInt3(pSource);
}

//------------------------------------------------------------------------------
inline vec XM_CALLCONV loadInt3A(const std::uint32_t* pSource) noexcept
{
    return DirectX::XMLoadInt3A(pSource);
}

//------------------------------------------------------------------------------
inline vec XM_CALLCONV loadFloat3(const float3* pSource) noexcept
{
    return DirectX::XMLoadFloat3(pSource);
}

//------------------------------------------------------------------------------
inline vec XM_CALLCONV loadFloat3A(const float3a* pSource) noexcept
{
    return DirectX::XMLoadFloat3A(pSource);
}

//------------------------------------------------------------------------------
inline vec XM_CALLCONV loadSInt3(const int3* pSource) noexcept
{
    return DirectX::XMLoadSInt3(pSource);
}

//------------------------------------------------------------------------------
inline vec XM_CALLCONV loadUInt3(const uint3* pSource) noexcept
{
    return DirectX::XMLoadUInt3(pSource);
}

//------------------------------------------------------------------------------
inline vec XM_CALLCONV loadInt4(const std::uint32_t* pSource) noexcept
{
    return DirectX::XMLoadInt4(pSource);
}

//------------------------------------------------------------------------------
inline vec XM_CALLCONV loadInt4A(const std::uint32_t* pSource) noexcept
{
    return DirectX::XMLoadInt4A(pSource);
}

//------------------------------------------------------------------------------
inline vec XM_CALLCONV loadFloat4(const float4* pSource) noexcept
{
    return DirectX::XMLoadFloat4(pSource);
}

//------------------------------------------------------------------------------
inline vec XM_CALLCONV loadFloat4A(const float4a* pSource) noexcept
{
    return DirectX::XMLoadFloat4A(pSource);
}

//------------------------------------------------------------------------------
inline vec XM_CALLCONV loadSInt4(const int4* pSource) noexcept
{
    return DirectX::XMLoadSInt4(pSource);
}

//------------------------------------------------------------------------------
inline vec XM_CALLCONV loadUInt4(const uint4* pSource) noexcept
{
    return DirectX::XMLoadUInt4(pSource);
}

//------------------------------------------------------------------------------
inline mat XM_CALLCONV loadFloat3x3(const float3x3* pSource) noexcept
{
    return DirectX::XMLoadFloat3x3(pSource);
}

//------------------------------------------------------------------------------
inline mat XM_CALLCONV loadFloat4x3(const float4x3* pSource) noexcept
{
    return DirectX::XMLoadFloat4x3(pSource);
}

//------------------------------------------------------------------------------
inline mat XM_CALLCONV loadFloat4x3A(const float4x3a* pSource) noexcept
{
    return DirectX::XMLoadFloat4x3A(pSource);
}

//------------------------------------------------------------------------------
inline mat XM_CALLCONV loadFloat3x4(const float3x4* pSource) noexcept
{
    return DirectX::XMLoadFloat3x4(pSource);
}

//------------------------------------------------------------------------------
inline mat XM_CALLCONV loadFloat3x4A(const float3x4a* pSource) noexcept
{
    return DirectX::XMLoadFloat3x4A(pSource);
}

//------------------------------------------------------------------------------
inline mat XM_CALLCONV loadFloat4x4(const float4x4* pSource) noexcept
{
    return DirectX::XMLoadFloat4x4(pSource);
}

//------------------------------------------------------------------------------
inline mat XM_CALLCONV loadFloat4x4A(const float4x4a* pSource) noexcept
{
    return DirectX::XMLoadFloat4x4A(pSource);
}

/****************************************************************************
 *
 * Vector and matrix store operations
 *
 ****************************************************************************/

//------------------------------------------------------------------------------
inline void XM_CALLCONV storeInt(std::uint32_t* pDestination, fvec V) noexcept
{
    DirectX::XMStoreInt(pDestination, V);
}

//------------------------------------------------------------------------------
inline void XM_CALLCONV storeFloat(float* pDestination, fvec V) noexcept
{
    DirectX::XMStoreFloat(pDestination, V);
}

//------------------------------------------------------------------------------
inline void XM_CALLCONV storeInt2(std::uint32_t* pDestination, fvec V) noexcept
{
    DirectX::XMStoreInt2(pDestination, V);
}

//------------------------------------------------------------------------------
inline void XM_CALLCONV storeInt2A(std::uint32_t* pDestination, fvec V) noexcept
{
    DirectX::XMStoreInt2A(pDestination, V);
}

//------------------------------------------------------------------------------
inline void XM_CALLCONV storeFloat2(float2* pDestination, fvec V) noexcept
{
    DirectX::XMStoreFloat2(pDestination, V);
}

//------------------------------------------------------------------------------
inline void XM_CALLCONV storeFloat2A(float2a* pDestination, fvec V) noexcept
{
    DirectX::XMStoreFloat2A(pDestination, V);
}

//------------------------------------------------------------------------------
inline void XM_CALLCONV storeSInt2(int2* pDestination, fvec V) noexcept
{
    DirectX::XMStoreSInt2(pDestination, V);
}

//------------------------------------------------------------------------------
inline void XM_CALLCONV storeUInt2(uint2* pDestination, fvec V) noexcept
{
    DirectX::XMStoreUInt2(pDestination, V);
}

//------------------------------------------------------------------------------
inline void XM_CALLCONV storeInt3(std::uint32_t* pDestination, fvec V) noexcept
{
    DirectX::XMStoreInt3(pDestination, V);
}

//------------------------------------------------------------------------------
inline void XM_CALLCONV storeInt3A(std::uint32_t* pDestination, fvec V) noexcept
{
    DirectX::XMStoreInt3A(pDestination, V);
}

//------------------------------------------------------------------------------
inline void XM_CALLCONV storeFloat3(float3* pDestination, fvec V) noexcept
{
    DirectX::XMStoreFloat3(pDestination, V);
}

//------------------------------------------------------------------------------
inline void XM_CALLCONV storeFloat3A(float3a* pDestination, fvec V) noexcept
{
    DirectX::XMStoreFloat3A(pDestination, V);
}

//------------------------------------------------------------------------------
inline void XM_CALLCONV storeSInt3(int3* pDestination, fvec V) noexcept
{
    DirectX::XMStoreSInt3(pDestination, V);
}

//------------------------------------------------------------------------------
inline void XM_CALLCONV storeUInt3(uint3* pDestination, fvec V) noexcept
{
    DirectX::XMStoreUInt3(pDestination, V);
}

//------------------------------------------------------------------------------
inline void XM_CALLCONV storeInt4(std::uint32_t* pDestination, fvec V) noexcept
{
    DirectX::XMStoreInt4(pDestination, V);
}

//------------------------------------------------------------------------------
inline void XM_CALLCONV storeInt4A(std::uint32_t* pDestination, fvec V) noexcept
{
    DirectX::XMStoreInt4A(pDestination, V);
}

//------------------------------------------------------------------------------
inline void XM_CALLCONV storeFloat4(float4* pDestination, fvec V) noexcept
{
    DirectX::XMStoreFloat4(pDestination, V);
}

//------------------------------------------------------------------------------
inline void XM_CALLCONV storeFloat4A(float4a* pDestination, fvec V) noexcept
{
    DirectX::XMStoreFloat4A(pDestination, V);
}

//------------------------------------------------------------------------------
inline void XM_CALLCONV storeSInt4(int4* pDestination, fvec V) noexcept
{
    DirectX::XMStoreSInt4(pDestination, V);
}

//------------------------------------------------------------------------------
inline void XM_CALLCONV storeUInt4(uint4* pDestination, fvec V) noexcept
{
    DirectX::XMStoreUInt4(pDestination, V);
}

//------------------------------------------------------------------------------
inline void XM_CALLCONV storeFloat3x3(float3x3* pDestination, fmat M) noexcept
{
    DirectX::XMStoreFloat3x3(pDestination, M);
}

//------------------------------------------------------------------------------
inline void XM_CALLCONV storeFloat4x3(float4x3* pDestination, fmat M) noexcept
{
    DirectX::XMStoreFloat4x3(pDestination, M);
}

//------------------------------------------------------------------------------
inline void XM_CALLCONV storeFloat4x3A(float4x3a* pDestination, fmat M) noexcept
{
    DirectX::XMStoreFloat4x3A(pDestination, M);
}

//------------------------------------------------------------------------------
inline void XM_CALLCONV storeFloat3x4(float3x4* pDestination, fmat M) noexcept
{
    DirectX::XMStoreFloat3x4(pDestination, M);
}

//------------------------------------------------------------------------------
inline void XM_CALLCONV storeFloat3x4A(float3x4a* pDestination, fmat M) noexcept
{
    DirectX::XMStoreFloat3x4A(pDestination, M);
}

//------------------------------------------------------------------------------
inline void XM_CALLCONV storeFloat4x4(float4x4* pDestination, fmat M) noexcept
{
    DirectX::XMStoreFloat4x4(pDestination, M);
}

//------------------------------------------------------------------------------
inline void XM_CALLCONV storeFloat4x4A(float4x4a* pDestination, fmat M) noexcept
{
    DirectX::XMStoreFloat4x4A(pDestination, M);
}

}
//NOLINTEND(readability-identifier-naming)
