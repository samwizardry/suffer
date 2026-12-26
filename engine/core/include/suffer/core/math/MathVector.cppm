module;

#include <DirectXMath.h>

export module suffer.math:vector;

import std;

import :types;

//NOLINTBEGIN(readability-identifier-naming)
export namespace suffer::math {

//-------------------------------------------------------------------------------------
// DirectXMathVector.inl -- SIMD C++ Math library
//
// Copyright (c) Microsoft Corporation.
// Licensed under the MIT License.
//
// https://go.microsoft.com/fwlink/?LinkID=615560
//-------------------------------------------------------------------------------------

/****************************************************************************
 *
 * General Vector
 *
 ****************************************************************************/

//------------------------------------------------------------------------------
// Assignment operations
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Return a vector with all elements equaling zero
inline vec XM_CALLCONV vecZero() noexcept
{
    return DirectX::XMVectorZero();
}

//------------------------------------------------------------------------------
// Initialize a vector with four floating point values
inline vec XM_CALLCONV vecSet(float x, float y, float z, float w) noexcept
{
    return DirectX::XMVectorSet(x, y, z, w);
}

//------------------------------------------------------------------------------
// Initialize a vector with four integer values
inline vec XM_CALLCONV vecSetInt(std::uint32_t x, std::uint32_t y, std::uint32_t z, std::uint32_t w) noexcept
{
    return DirectX::XMVectorSetInt(x, y, z, w);
}

//------------------------------------------------------------------------------
// Initialize a vector with a replicated floating point value
inline vec XM_CALLCONV vecReplicate(float Value) noexcept
{
    return DirectX::XMVectorReplicate(Value);
}

//------------------------------------------------------------------------------
// Initialize a vector with a replicated floating point value passed by pointer
inline vec XM_CALLCONV vecReplicatePtr(const float* pValue) noexcept
{
    return DirectX::XMVectorReplicatePtr(pValue);
}

//------------------------------------------------------------------------------
// Initialize a vector with a replicated integer value
inline vec XM_CALLCONV vecReplicateInt(std::uint32_t Value) noexcept
{
    return DirectX::XMVectorReplicateInt(Value);
}

//------------------------------------------------------------------------------
// Initialize a vector with a replicated integer value passed by pointer
inline vec XM_CALLCONV vecReplicateIntPtr(const std::uint32_t* pValue) noexcept
{
    return DirectX::XMVectorReplicateIntPtr(pValue);
}

//------------------------------------------------------------------------------
// Initialize a vector with all bits set (true mask)
inline vec XM_CALLCONV vecTrueInt() noexcept
{
    return DirectX::XMVectorTrueInt();
}

//------------------------------------------------------------------------------
// Initialize a vector with all bits clear (false mask)
inline vec XM_CALLCONV vecFalseInt() noexcept
{
    return DirectX::XMVectorFalseInt();
}

//------------------------------------------------------------------------------
// Replicate the x component of the vector
inline vec XM_CALLCONV vecSplatX(fvec V) noexcept
{
    return DirectX::XMVectorSplatX(V);
}

//------------------------------------------------------------------------------
// Replicate the y component of the vector
inline vec XM_CALLCONV vecSplatY(fvec V) noexcept
{
    return DirectX::XMVectorSplatY(V);
}

//------------------------------------------------------------------------------
// Replicate the z component of the vector
inline vec XM_CALLCONV vecSplatZ(fvec V) noexcept
{
    return DirectX::XMVectorSplatZ(V);
}

//------------------------------------------------------------------------------
// Replicate the w component of the vector
inline vec XM_CALLCONV vecSplatW(fvec V) noexcept
{
    return DirectX::XMVectorSplatW(V);
}

//------------------------------------------------------------------------------
// Return a vector of 1.0f,1.0f,1.0f,1.0f
inline vec XM_CALLCONV vecSplatOne() noexcept
{
    return DirectX::XMVectorSplatOne();
}

//------------------------------------------------------------------------------
// Return a vector of INF,INF,INF,INF
inline vec XM_CALLCONV vecSplatInfinity() noexcept
{
    return DirectX::XMVectorSplatInfinity();
}

//------------------------------------------------------------------------------
// Return a vector of Q_NAN,Q_NAN,Q_NAN,Q_NAN
inline vec XM_CALLCONV vecSplatQNaN() noexcept
{
    return DirectX::XMVectorSplatQNaN();
}

//------------------------------------------------------------------------------
// Return a vector of 1.192092896e-7f,1.192092896e-7f,1.192092896e-7f,1.192092896e-7f
inline vec XM_CALLCONV vecSplatEpsilon() noexcept
{
    return DirectX::XMVectorSplatEpsilon();
}

//------------------------------------------------------------------------------
// Return a vector of -0.0f (0x80000000),-0.0f,-0.0f,-0.0f
inline vec XM_CALLCONV vecSplatSignMask() noexcept
{
    return DirectX::XMVectorSplatSignMask();
}

//------------------------------------------------------------------------------
// Return a floating point value via an index. This is not a recommended
// function to use due to performance loss.
inline float XM_CALLCONV vecGetByIndex(fvec V, std::size_t i) noexcept
{
    return DirectX::XMVectorGetByIndex(V, i);
}

//------------------------------------------------------------------------------
// Return the X component in an FPU register.
inline float XM_CALLCONV vecGetX(fvec V) noexcept
{
    return DirectX::XMVectorGetX(V);
}

// Return the Y component in an FPU register.
inline float XM_CALLCONV vecGetY(fvec V) noexcept
{
    return DirectX::XMVectorGetY(V);
}

// Return the Z component in an FPU register.
inline float XM_CALLCONV vecGetZ(fvec V) noexcept
{
    return DirectX::XMVectorGetZ(V);
}

// Return the W component in an FPU register.
inline float XM_CALLCONV vecGetW(fvec V) noexcept
{
    return DirectX::XMVectorGetW(V);
}

//------------------------------------------------------------------------------

// Store a component indexed by i into a 32 bit float location in memory.
inline void XM_CALLCONV vecGetByIndexPtr(float* f, fvec V, std::size_t i) noexcept
{
    DirectX::XMVectorGetByIndexPtr(f, V, i);
}

//------------------------------------------------------------------------------

// Store the X component into a 32 bit float location in memory.
inline void XM_CALLCONV vecGetXPtr(float* x, fvec V) noexcept
{
    DirectX::XMVectorGetXPtr(x, V);
}

// Store the Y component into a 32 bit float location in memory.
inline void XM_CALLCONV vecGetYPtr(float* y, fvec V) noexcept
{
    DirectX::XMVectorGetYPtr(y, V);
}

// Store the Z component into a 32 bit float location in memory.
inline void XM_CALLCONV vecGetZPtr(float* z, fvec V) noexcept
{
    DirectX::XMVectorGetZPtr(z, V);
}

// Store the W component into a 32 bit float location in memory.
inline void XM_CALLCONV vecGetWPtr(float* w, fvec V) noexcept
{
    DirectX::XMVectorGetWPtr(w, V);
}

//------------------------------------------------------------------------------

// Return an integer value via an index. This is not a recommended
// function to use due to performance loss.
inline std::uint32_t XM_CALLCONV vecGetIntByIndex(fvec V, std::size_t i) noexcept
{
    return DirectX::XMVectorGetIntByIndex(V, i);
}

//------------------------------------------------------------------------------

// Return the X component in an integer register.
inline std::uint32_t XM_CALLCONV vecGetIntX(fvec V) noexcept
{
    return DirectX::XMVectorGetIntX(V);
}

// Return the Y component in an integer register.
inline std::uint32_t XM_CALLCONV vecGetIntY(fvec V) noexcept
{
    return DirectX::XMVectorGetIntY(V);
}

// Return the Z component in an integer register.
inline std::uint32_t XM_CALLCONV vecGetIntZ(fvec V) noexcept
{
    return DirectX::XMVectorGetIntZ(V);
}

// Return the W component in an integer register.
inline std::uint32_t XM_CALLCONV vecGetIntW(fvec V) noexcept
{
    return DirectX::XMVectorGetIntW(V);
}

//------------------------------------------------------------------------------

// Store a component indexed by i into a 32 bit integer location in memory.
inline void XM_CALLCONV vecGetIntByIndexPtr(std::uint32_t* x, fvec V, std::size_t i) noexcept
{
    DirectX::XMVectorGetIntByIndexPtr(x, V, i);
}

//------------------------------------------------------------------------------

// Store the X component into a 32 bit integer location in memory.
inline void XM_CALLCONV vecGetIntXPtr(std::uint32_t* x, fvec V) noexcept
{
    DirectX::XMVectorGetIntXPtr(x, V);
}

// Store the Y component into a 32 bit integer location in memory.
inline void XM_CALLCONV vecGetIntYPtr(std::uint32_t* y, fvec V) noexcept
{
    DirectX::XMVectorGetIntYPtr(y, V);
}

// Store the Z component into a 32 bit integer locaCantion in memory.
inline void XM_CALLCONV vecGetIntZPtr(std::uint32_t* z, fvec V) noexcept
{
    DirectX::XMVectorGetIntZPtr(z, V);
}

// Store the W component into a 32 bit integer location in memory.
inline void XM_CALLCONV vecGetIntWPtr(std::uint32_t* w, fvec V) noexcept
{
    DirectX::XMVectorGetIntWPtr(w, V);
}

//------------------------------------------------------------------------------

// Set a single indexed floating point component
inline vec XM_CALLCONV vecSetByIndex(fvec V, float f, std::size_t i) noexcept
{
    return DirectX::XMVectorSetByIndex(V, f, i);
}

//------------------------------------------------------------------------------

// Sets the X component of a vector to a passed floating point value
inline vec XM_CALLCONV vecSetX(fvec V, float x) noexcept
{
    return DirectX::XMVectorSetX(V, x);
}

// Sets the Y component of a vector to a passed floating point value
inline vec XM_CALLCONV vecSetY(fvec V, float y) noexcept
{
    return DirectX::XMVectorSetY(V, y);
}
// Sets the Z component of a vector to a passed floating point value
inline vec XM_CALLCONV vecSetZ(fvec V, float z) noexcept
{
    return DirectX::XMVectorSetZ(V, z);
}

// Sets the W component of a vector to a passed floating point value
inline vec XM_CALLCONV vecSetW(fvec V, float w) noexcept
{
    return DirectX::XMVectorSetW(V, w);
}

//------------------------------------------------------------------------------

// Sets a component of a vector to a floating point value passed by pointer
inline vec XM_CALLCONV vecSetByIndexPtr(fvec V, const float* f, std::size_t i) noexcept
{
    return DirectX::XMVectorSetByIndexPtr(V, f, i);
}

//------------------------------------------------------------------------------

// Sets the X component of a vector to a floating point value passed by pointer
inline vec XM_CALLCONV vecSetXPtr(fvec V, const float* x) noexcept
{
    return DirectX::XMVectorSetXPtr(V, x);
}

// Sets the Y component of a vector to a floating point value passed by pointer
inline vec XM_CALLCONV vecSetYPtr(fvec V, const float* y) noexcept
{
    return DirectX::XMVectorSetYPtr(V, y);
}

// Sets the Z component of a vector to a floating point value passed by pointer
inline vec XM_CALLCONV vecSetZPtr(fvec V, const float* z) noexcept
{
    return DirectX::XMVectorSetZPtr(V, z);
}

// Sets the W component of a vector to a floating point value passed by pointer
inline vec XM_CALLCONV vecSetWPtr(fvec V, const float* w) noexcept
{
    return DirectX::XMVectorSetWPtr(V, w);
}

//------------------------------------------------------------------------------

// Sets a component of a vector to an integer passed by value
inline vec XM_CALLCONV vecSetIntByIndex(fvec V, std::uint32_t x, std::size_t i) noexcept
{
    return DirectX::XMVectorSetIntByIndex(V, x, i);
}

//------------------------------------------------------------------------------

// Sets the X component of a vector to an integer passed by value
inline vec XM_CALLCONV vecSetIntX(fvec V, std::uint32_t x) noexcept
{
    return DirectX::XMVectorSetIntX(V, x);
}

// Sets the Y component of a vector to an integer passed by value
inline vec XM_CALLCONV vecSetIntY(fvec V, std::uint32_t y) noexcept
{
    return DirectX::XMVectorSetIntY(V, y);
}

// Sets the Z component of a vector to an integer passed by value
inline vec XM_CALLCONV vecSetIntZ(fvec V, std::uint32_t z) noexcept
{
    return DirectX::XMVectorSetIntZ(V, z);
}

// Sets the W component of a vector to an integer passed by value
inline vec XM_CALLCONV vecSetIntW(fvec V, std::uint32_t w) noexcept
{
    return DirectX::XMVectorSetIntW(V, w);
}

//------------------------------------------------------------------------------

// Sets a component of a vector to an integer value passed by pointer
inline vec XM_CALLCONV vecSetIntByIndexPtr(fvec V, const std::uint32_t* x, std::size_t i) noexcept
{
    return DirectX::XMVectorSetIntByIndexPtr(V, x, i);
}

//------------------------------------------------------------------------------

// Sets the X component of a vector to an integer value passed by pointer
inline vec XM_CALLCONV vecSetIntXPtr(fvec V, const std::uint32_t* x) noexcept
{
    return DirectX::XMVectorSetIntXPtr(V, x);
}

// Sets the Y component of a vector to an integer value passed by pointer
inline vec XM_CALLCONV vecSetIntYPtr(fvec V, const std::uint32_t* y) noexcept
{
    return DirectX::XMVectorSetIntYPtr(V, y);
}

// Sets the Z component of a vector to an integer value passed by pointer
inline vec XM_CALLCONV vecSetIntZPtr(fvec V, const std::uint32_t* z) noexcept
{
    return DirectX::XMVectorSetIntZPtr(V, z);
}

// Sets the W component of a vector to an integer value passed by pointer
inline vec XM_CALLCONV vecSetIntWPtr(fvec V, const std::uint32_t* w) noexcept
{
    return DirectX::XMVectorSetIntWPtr(V, w);
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV vecSwizzle(fvec V, std::uint32_t E0, std::uint32_t E1, std::uint32_t E2, std::uint32_t E3) noexcept
{
    return DirectX::XMVectorSwizzle(V, E0, E1, E2, E3);
}

//------------------------------------------------------------------------------
inline vec XM_CALLCONV vecPermute(fvec V1, fvec V2, std::uint32_t PermuteX, std::uint32_t PermuteY, std::uint32_t PermuteZ, std::uint32_t PermuteW) noexcept
{
    return DirectX::XMVectorPermute(V1, V2, PermuteX, PermuteY, PermuteZ, PermuteW);
}

//------------------------------------------------------------------------------
// Define a control vector to be used in XMVectorSelect
// operations.  The four integers specified in XMVectorSelectControl
// serve as indices to select between components in two vectors.
// The first index controls selection for the first component of
// the vectors involved in a select operation, the second index
// controls selection for the second component etc.  A value of
// zero for an index causes the corresponding component from the first
// vector to be selected whereas a one causes the component from the
// second vector to be selected instead.

inline vec XM_CALLCONV vecSelectControl(std::uint32_t VectorIndex0, std::uint32_t VectorIndex1, std::uint32_t VectorIndex2, std::uint32_t VectorIndex3) noexcept
{
    return DirectX::XMVectorSelectControl(VectorIndex0, VectorIndex1, VectorIndex2, VectorIndex3);
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV vecSelect(fvec V1, fvec V2, fvec Control) noexcept
{
    return DirectX::XMVectorSelect(V1, V2, Control);
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV vecMergeXY(fvec V1, fvec V2) noexcept
{
    return DirectX::XMVectorMergeXY(V1, V2);
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV vecMergeZW(fvec V1, fvec V2) noexcept
{
    return DirectX::XMVectorMergeZW(V1, V2);
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV vecShiftLeft(fvec V1, fvec V2, std::uint32_t Elements) noexcept
{
    return DirectX::XMVectorShiftLeft(V1, V2, Elements);
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV vecRotateLeft(fvec V, std::uint32_t Elements) noexcept
{
    return DirectX::XMVectorRotateLeft(V, Elements);
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV vecRotateRight(fvec V, std::uint32_t Elements) noexcept
{
    return DirectX::XMVectorRotateRight(V, Elements);
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV vecInsert(fvec VD, fvec VS, std::uint32_t VSLeftRotateElements, std::uint32_t Select0, std::uint32_t Select1, std::uint32_t Select2, std::uint32_t Select3) noexcept
{
    return DirectX::XMVectorInsert(VD, VS, VSLeftRotateElements, Select0, Select1, Select2, Select3);
}

//------------------------------------------------------------------------------
// Comparison operations
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------

inline vec XM_CALLCONV vecEqual(fvec V1, fvec V2) noexcept
{
    return DirectX::XMVectorEqual(V1, V2);
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV vecEqualR(std::uint32_t* pCR, fvec V1, fvec V2) noexcept
{
    return DirectX::XMVectorEqualR(pCR, V1, V2);
}

//------------------------------------------------------------------------------
// Treat the components of the vectors as unsigned integers and
// compare individual bits between the two.  This is useful for
// comparing control vectors and result vectors returned from
// other comparison operations.

inline vec XM_CALLCONV vecEqualInt(fvec V1, fvec V2) noexcept
{
    return DirectX::XMVectorEqualInt(V1, V2);
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV vecEqualIntR(std::uint32_t* pCR, fvec V1, fvec V2) noexcept
{
    return DirectX::XMVectorEqualIntR(pCR, V1, V2);
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV vecNearEqual(fvec V1, fvec V2, fvec Epsilon) noexcept
{
    return DirectX::XMVectorNearEqual(V1, V2, Epsilon);
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV vecNotEqual(fvec V1, fvec V2) noexcept
{
    return DirectX::XMVectorNotEqual(V1, V2);
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV vecNotEqualInt(fvec V1, fvec V2) noexcept
{
    return DirectX::XMVectorNotEqualInt(V1, V2);
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV vecGreater(fvec V1, fvec V2) noexcept
{
    return DirectX::XMVectorGreater(V1, V2);
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV vecGreaterR(std::uint32_t* pCR, fvec V1, fvec V2) noexcept
{
    return DirectX::XMVectorGreaterR(pCR, V1, V2);
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV vecGreaterOrEqual(fvec V1, fvec V2) noexcept
{
    return DirectX::XMVectorGreaterOrEqual(V1, V2);
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV vecGreaterOrEqualR(std::uint32_t* pCR, fvec V1, fvec V2) noexcept
{
    return DirectX::XMVectorGreaterOrEqualR(pCR, V1, V2);
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV vecLess(fvec V1, fvec V2) noexcept
{
    return DirectX::XMVectorLess(V1, V2);
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV vecLessOrEqual(fvec V1, fvec V2) noexcept
{
    return DirectX::XMVectorLessOrEqual(V1, V2);
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV vecInBounds(fvec V, fvec Bounds) noexcept
{
    return DirectX::XMVectorInBounds(V, Bounds);
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV vecInBoundsR(std::uint32_t* pCR, fvec V, fvec Bounds) noexcept
{
    return DirectX::XMVectorInBoundsR(pCR, V, Bounds);
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV vecIsNaN(fvec V) noexcept
{
    return DirectX::XMVectorIsNaN(V);
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV vecIsInfinite(fvec V) noexcept
{
    return DirectX::XMVectorIsInfinite(V);
}

//------------------------------------------------------------------------------
// Rounding and clamping operations
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------

inline vec XM_CALLCONV vecMin(fvec V1, fvec V2) noexcept
{
    return DirectX::XMVectorMin(V1, V2);
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV vecMax(fvec V1, fvec V2) noexcept
{
    return DirectX::XMVectorMax(V1, V2);
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV vecRound(fvec V) noexcept
{
    return DirectX::XMVectorRound(V);
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV vecTruncate(fvec V) noexcept
{
    return DirectX::XMVectorTruncate(V);
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV vecFloor(fvec V) noexcept
{
    return DirectX::XMVectorFloor(V);
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV vecCeiling(fvec V) noexcept
{
    return DirectX::XMVectorCeiling(V);
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV vecClamp(fvec V, fvec Min, fvec Max) noexcept
{
    return DirectX::XMVectorClamp(V, Min, Max);
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV vecSaturate(fvec V) noexcept
{
    return DirectX::XMVectorSaturate(V);
}

//------------------------------------------------------------------------------
// Bitwise logical operations
//------------------------------------------------------------------------------

inline vec XM_CALLCONV vecAndInt(fvec V1, fvec V2) noexcept
{
    return DirectX::XMVectorAndInt(V1, V2);
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV vecAndCInt(fvec V1, fvec V2) noexcept
{
    return DirectX::XMVectorAndCInt(V1, V2);
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV vecOrInt(fvec V1, fvec V2) noexcept
{
    return DirectX::XMVectorOrInt(V1, V2);
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV vecNorInt(fvec V1, fvec V2) noexcept
{
    return DirectX::XMVectorNorInt(V1, V2);
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV vecXorInt(fvec V1, fvec V2) noexcept
{
    return DirectX::XMVectorXorInt(V1, V2);
}

//------------------------------------------------------------------------------
// Computation operations
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------

inline vec XM_CALLCONV vecNegate(fvec V) noexcept
{
    return DirectX::XMVectorNegate(V);
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV vecAdd(fvec V1, fvec V2) noexcept
{
    return DirectX::XMVectorAdd(V1, V2);
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV vecSum(fvec V) noexcept
{
    return DirectX::XMVectorSum(V);
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV vecAddAngles(fvec V1, fvec V2) noexcept
{
    return DirectX::XMVectorAddAngles(V1, V2);
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV vecSubtract(fvec V1, fvec V2) noexcept
{
    return DirectX::XMVectorSubtract(V1, V2);
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV vecSubtractAngles(fvec V1, fvec V2) noexcept
{
    return DirectX::XMVectorSubtractAngles(V1, V2);
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV vecMultiply(fvec V1, fvec V2) noexcept
{
    return DirectX::XMVectorMultiply(V1, V2);
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV vecMultiplyAdd(fvec V1, fvec V2, fvec V3) noexcept
{
    return DirectX::XMVectorMultiplyAdd(V1, V2, V3);
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV vecDivide(fvec V1, fvec V2) noexcept
{
    return DirectX::XMVectorDivide(V1, V2);
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV vecNegativeMultiplySubtract(fvec V1, fvec V2, fvec V3) noexcept
{
    return DirectX::XMVectorNegativeMultiplySubtract(V1, V2, V3);
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV vecScale(fvec V, float ScaleFactor) noexcept
{
    return DirectX::XMVectorScale(V, ScaleFactor);
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV vecReciprocalEst(fvec V) noexcept
{
    return DirectX::XMVectorReciprocalEst(V);
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV vecReciprocal(fvec V) noexcept
{
    return DirectX::XMVectorReciprocal(V);
}

//------------------------------------------------------------------------------
// Return an estimated square root
inline vec XM_CALLCONV vecSqrtEst(fvec V) noexcept
{
    return DirectX::XMVectorSqrtEst(V);
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV vecSqrt(fvec V) noexcept
{
    return DirectX::XMVectorSqrt(V);
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV vecReciprocalSqrtEst(fvec V) noexcept
{
    return DirectX::XMVectorReciprocalSqrtEst(V);
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV vecReciprocalSqrt(fvec V) noexcept
{
    return DirectX::XMVectorReciprocalSqrt(V);
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV vecExp2(fvec V) noexcept
{
    return DirectX::XMVectorExp2(V);
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV vecExp10(fvec V) noexcept
{
    return DirectX::XMVectorExp10(V);
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV vecExpE(fvec V) noexcept
{
    return DirectX::XMVectorExpE(V);
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV vecExp(fvec V) noexcept
{
    return DirectX::XMVectorExp(V);
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV vecLog2(fvec V) noexcept
{
    return DirectX::XMVectorLog2(V);
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV vecLog10(fvec V) noexcept
{
    return DirectX::XMVectorLog10(V);
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV vecLogE(fvec V) noexcept
{
    return DirectX::XMVectorLogE(V);
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV vecLog(fvec V) noexcept
{
    return DirectX::XMVectorLog(V);
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV vecPow(fvec V1, fvec V2) noexcept
{
    return DirectX::XMVectorPow(V1, V2);
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV vecAbs(fvec V) noexcept
{
    return DirectX::XMVectorAbs(V);
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV vecMod(fvec V1, fvec V2) noexcept
{
    return DirectX::XMVectorMod(V1, V2);
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV vecModAngles(fvec Angles) noexcept
{
    return DirectX::XMVectorModAngles(Angles);
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV vecSin(fvec V) noexcept
{
    return DirectX::XMVectorSin(V);
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV vecCos(fvec V) noexcept
{
    return DirectX::XMVectorCos(V);
}

//------------------------------------------------------------------------------

inline void XM_CALLCONV vecSinCos(vec* pSin, vec* pCos, fvec V) noexcept
{
    DirectX::XMVectorSinCos(pSin, pCos, V);
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV vecTan(fvec V) noexcept
{
    return DirectX::XMVectorTan(V);
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV vecSinH(fvec V) noexcept
{
    return DirectX::XMVectorSinH(V);
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV vecCosH(fvec V) noexcept
{
    return DirectX::XMVectorCosH(V);
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV vecTanH(fvec V) noexcept
{
    return DirectX::XMVectorTanH(V);
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV vecASin(fvec V) noexcept
{
    return DirectX::XMVectorASin(V);
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV vecACos(fvec V) noexcept
{
    return DirectX::XMVectorACos(V);
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV vecATan(fvec V) noexcept
{
    return DirectX::XMVectorATan(V);
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV vecATan2(fvec Y, fvec X) noexcept
{
    return DirectX::XMVectorATan2(Y, X);
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV vecSinEst(fvec V) noexcept
{
    return DirectX::XMVectorSinEst(V);
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV vecCosEst(fvec V) noexcept
{
    return DirectX::XMVectorCosEst(V);
}

//------------------------------------------------------------------------------

inline void XM_CALLCONV vecSinCosEst(vec* pSin, vec* pCos, fvec V) noexcept
{
    DirectX::XMVectorSinCosEst(pSin, pCos, V);
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV vecTanEst(fvec V) noexcept
{
    return DirectX::XMVectorTanEst(V);
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV vecASinEst(fvec V) noexcept
{
    return DirectX::XMVectorASinEst(V);
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV vecACosEst(fvec V) noexcept
{
    return DirectX::XMVectorACosEst(V);
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV vecATanEst(fvec V) noexcept
{
    return DirectX::XMVectorATanEst(V);
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV vecATan2Est(fvec Y, fvec X) noexcept
{
    return DirectX::XMVectorATan2Est(Y, X);
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV vecLerp(fvec V0, fvec V1, float t) noexcept
{
    return DirectX::XMVectorLerp(V0, V1, t);
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV vecLerpV(fvec V0, fvec V1, fvec T) noexcept
{
    return DirectX::XMVectorLerpV(V0, V1, T);
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV vecHermite(fvec Position0, fvec Tangent0, fvec Position1, gvec Tangent1, float t) noexcept
{
    return DirectX::XMVectorHermite(Position0, Tangent0, Position1, Tangent1, t);
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV vecHermiteV(fvec Position0, fvec Tangent0, fvec Position1, gvec Tangent1, hvec T) noexcept
{
    return DirectX::XMVectorHermiteV(Position0, Tangent0, Position1, Tangent1, T);
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV vecCatmullRom(fvec Position0, fvec Position1, fvec Position2, gvec Position3, float t) noexcept
{
    return DirectX::XMVectorCatmullRom(Position0, Position1, Position2, Position3, t);
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV vecCatmullRomV(fvec Position0, fvec Position1, fvec Position2, gvec Position3, hvec T) noexcept
{
    return DirectX::XMVectorCatmullRomV(Position0, Position1, Position2, Position3, T);
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV vecBaryCentric(fvec Position0, fvec Position1, fvec Position2, float f, float g) noexcept
{
    return DirectX::XMVectorBaryCentric(Position0, Position1, Position2, f, g);
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV vecBaryCentricV(fvec Position0, fvec Position1, fvec Position2, gvec F, hvec G) noexcept
{
    return DirectX::XMVectorBaryCentricV(Position0, Position1, Position2, F, G);
}

/****************************************************************************
 *
 * 2D Vector
 *
 ****************************************************************************/

//------------------------------------------------------------------------------
// Comparison operations
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------

inline bool XM_CALLCONV vec2Equal(fvec V1, fvec V2) noexcept
{
    return DirectX::XMVector2Equal(V1, V2);
}

//------------------------------------------------------------------------------

inline std::uint32_t XM_CALLCONV vec2EqualR(fvec V1, fvec V2) noexcept
{
    return DirectX::XMVector2EqualR(V1, V2);
}

//------------------------------------------------------------------------------

inline bool XM_CALLCONV vec2EqualInt(fvec V1, fvec V2) noexcept
{
    return DirectX::XMVector2EqualInt(V1, V2);
}

//------------------------------------------------------------------------------

inline std::uint32_t XM_CALLCONV vec2EqualIntR(fvec V1, fvec V2) noexcept
{
    return DirectX::XMVector2EqualIntR(V1, V2);
}

//------------------------------------------------------------------------------

inline bool XM_CALLCONV vec2NearEqual(fvec V1, fvec V2, fvec Epsilon) noexcept
{
    return DirectX::XMVector2NearEqual(V1, V2, Epsilon);
}

//------------------------------------------------------------------------------

inline bool XM_CALLCONV vec2NotEqual(fvec V1, fvec V2) noexcept
{
    return DirectX::XMVector2NotEqual(V1, V2);
}

//------------------------------------------------------------------------------

inline bool XM_CALLCONV vec2NotEqualInt(fvec V1, fvec V2) noexcept
{
    return DirectX::XMVector2NotEqualInt(V1, V2);
}

//------------------------------------------------------------------------------

inline bool XM_CALLCONV vec2Greater(fvec V1, fvec V2) noexcept
{
    return DirectX::XMVector2Greater(V1, V2);
}

//------------------------------------------------------------------------------

inline std::uint32_t XM_CALLCONV vec2GreaterR(fvec V1, fvec V2) noexcept
{
    return DirectX::XMVector2GreaterR(V1, V2);
}

//------------------------------------------------------------------------------

inline bool XM_CALLCONV vec2GreaterOrEqual(fvec V1, fvec V2) noexcept
{
    return DirectX::XMVector2GreaterOrEqual(V1, V2);
}

//------------------------------------------------------------------------------

inline std::uint32_t XM_CALLCONV vec2GreaterOrEqualR(fvec V1, fvec V2) noexcept
{
    return DirectX::XMVector2GreaterOrEqualR(V1, V2);
}

//------------------------------------------------------------------------------

inline bool XM_CALLCONV vec2Less(fvec V1, fvec V2) noexcept
{
    return DirectX::XMVector2Less(V1, V2);
}

//------------------------------------------------------------------------------

inline bool XM_CALLCONV vec2LessOrEqual(fvec V1, fvec V2) noexcept
{
    return DirectX::XMVector2LessOrEqual(V1, V2);
}

//------------------------------------------------------------------------------

inline bool XM_CALLCONV vec2InBounds(fvec V, fvec Bounds) noexcept
{
    return DirectX::XMVector2InBounds(V, Bounds);
}

//------------------------------------------------------------------------------

inline bool XM_CALLCONV vec2IsNaN(fvec V) noexcept
{
    return DirectX::XMVector2IsNaN(V);
}

//------------------------------------------------------------------------------

inline bool XM_CALLCONV vec2IsInfinite(fvec V) noexcept
{
    return DirectX::XMVector2IsInfinite(V);
}

//------------------------------------------------------------------------------
// Computation operations
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------

inline vec XM_CALLCONV vec2Dot(fvec V1, fvec V2) noexcept
{
    return DirectX::XMVector2Dot(V1, V2);
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV vec2Cross(fvec V1, fvec V2) noexcept
{
    return DirectX::XMVector2Cross(V1, V2);
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV vec2LengthSq(fvec V) noexcept
{
    return DirectX::XMVector2LengthSq(V);
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV vec2ReciprocalLengthEst(fvec V) noexcept
{
    return DirectX::XMVector2ReciprocalLengthEst(V);
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV vec2ReciprocalLength(fvec V) noexcept
{
    return DirectX::XMVector2ReciprocalLength(V);
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV vec2LengthEst(fvec V) noexcept
{
    return DirectX::XMVector2LengthEst(V);
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV vec2Length(fvec V) noexcept
{
    return DirectX::XMVector2Length(V);
}

//------------------------------------------------------------------------------
// XMVector2NormalizeEst uses a reciprocal estimate and
// returns QNaN on zero and infinite vectors.

inline vec XM_CALLCONV vec2NormalizeEst(fvec V) noexcept
{
    return DirectX::XMVector2NormalizeEst(V);
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV vec2Normalize(fvec V) noexcept
{
    return DirectX::XMVector2Normalize(V);
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV vec2ClampLength(fvec V, float LengthMin, float LengthMax) noexcept
{
    return DirectX::XMVector2ClampLength(V, LengthMin, LengthMax);
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV vec2ClampLengthV(fvec V, fvec LengthMin, fvec LengthMax) noexcept
{
    return DirectX::XMVector2ClampLengthV(V, LengthMin, LengthMax);
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV vec2Reflect(fvec Incident, fvec Normal) noexcept
{
    return DirectX::XMVector2Reflect(Incident, Normal);
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV vec2Refract(fvec Incident, fvec Normal, float RefractionIndex) noexcept
{
    return DirectX::XMVector2Refract(Incident, Normal, RefractionIndex);
}

//------------------------------------------------------------------------------

// Return the refraction of a 2D vector
inline vec XM_CALLCONV vec2RefractV(fvec Incident, fvec Normal, fvec RefractionIndex) noexcept
{
    return DirectX::XMVector2RefractV(Incident, Normal, RefractionIndex);
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV vec2Orthogonal(fvec V) noexcept
{
    return DirectX::XMVector2Orthogonal(V);
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV vec2AngleBetweenNormalsEst(fvec N1, fvec N2) noexcept
{
    return DirectX::XMVector2AngleBetweenNormalsEst(N1, N2);
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV vec2AngleBetweenNormals(fvec N1, fvec N2) noexcept
{
    return DirectX::XMVector2AngleBetweenNormals(N1, N2);
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV vec2AngleBetweenVectors(fvec V1, fvec V2) noexcept
{
    return DirectX::XMVector2AngleBetweenVectors(V1, V2);
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV vec2LinePointDistance(fvec LinePoint1, fvec LinePoint2, fvec Point) noexcept
{
    return DirectX::XMVector2LinePointDistance(LinePoint1, LinePoint2, Point);
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV vec2IntersectLine(fvec Line1Point1, fvec Line1Point2, fvec Line2Point1, gvec Line2Point2) noexcept
{
    return DirectX::XMVector2IntersectLine(Line1Point1, Line1Point2, Line2Point1, Line2Point2);
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV vec2Transform(fvec V, fmat M) noexcept
{
    return DirectX::XMVector2Transform(V, M);
}

//------------------------------------------------------------------------------

inline float4* XM_CALLCONV vec2TransformStream(float4* pOutputStream, std::size_t OutputStride, const float2* pInputStream, std::size_t InputStride, std::size_t VectorCount, fmat M) noexcept
{
    return DirectX::XMVector2TransformStream(pOutputStream, OutputStride, pInputStream, InputStride, VectorCount, M);
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV vec2TransformCoord(fvec V, fmat M) noexcept
{
    return DirectX::XMVector2TransformCoord(V, M);
}

//------------------------------------------------------------------------------

inline float2* XM_CALLCONV vec2TransformCoordStream(float2* pOutputStream, std::size_t OutputStride, const float2* pInputStream, std::size_t InputStride, std::size_t VectorCount, fmat M) noexcept
{
    return DirectX::XMVector2TransformCoordStream(pOutputStream, OutputStride, pInputStream, InputStride, VectorCount, M);
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV vec2TransformNormal(fvec V, fmat M) noexcept
{
    return DirectX::XMVector2TransformNormal(V, M);
}

//------------------------------------------------------------------------------

inline float2* XM_CALLCONV vec2TransformNormalStream(float2* pOutputStream, std::size_t OutputStride, const float2* pInputStream, std::size_t InputStride, std::size_t VectorCount, fmat M) noexcept
{
    return DirectX::XMVector2TransformNormalStream(pOutputStream, OutputStride, pInputStream, InputStride, VectorCount, M);
}

/****************************************************************************
 *
 * 3D Vector
 *
 ****************************************************************************/

//------------------------------------------------------------------------------
// Comparison operations
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------

inline bool XM_CALLCONV vec3Equal(fvec V1, fvec V2) noexcept
{
    return DirectX::XMVector3Equal(V1, V2);
}

//------------------------------------------------------------------------------

inline std::uint32_t XM_CALLCONV vec3EqualR(fvec V1, fvec V2) noexcept
{
    return DirectX::XMVector3EqualR(V1, V2);
}

//------------------------------------------------------------------------------

inline bool XM_CALLCONV vec3EqualInt(fvec V1, fvec V2) noexcept
{
    return DirectX::XMVector3EqualInt(V1, V2);
}

//------------------------------------------------------------------------------

inline std::uint32_t XM_CALLCONV vec3EqualIntR(fvec V1, fvec V2) noexcept
{
    return DirectX::XMVector3EqualIntR(V1, V2);
}

//------------------------------------------------------------------------------

inline bool XM_CALLCONV vec3NearEqual(fvec V1, fvec V2, fvec Epsilon) noexcept
{
    return DirectX::XMVector3NearEqual(V1, V2, Epsilon);
}

//------------------------------------------------------------------------------

inline bool XM_CALLCONV vec3NotEqual(fvec V1, fvec V2) noexcept
{
    return DirectX::XMVector3NotEqual(V1, V2);
}

//------------------------------------------------------------------------------

inline bool XM_CALLCONV vec3NotEqualInt(fvec V1, fvec V2) noexcept
{
    return DirectX::XMVector3NotEqualInt(V1, V2);
}

//------------------------------------------------------------------------------

inline bool XM_CALLCONV vec3Greater(fvec V1, fvec V2) noexcept
{
    return DirectX::XMVector3Greater(V1, V2);
}

//------------------------------------------------------------------------------

inline std::uint32_t XM_CALLCONV vec3GreaterR(fvec V1, fvec V2) noexcept
{
    return DirectX::XMVector3GreaterR(V1, V2);
}

//------------------------------------------------------------------------------

inline bool XM_CALLCONV vec3GreaterOrEqual(fvec V1, fvec V2) noexcept
{
    return DirectX::XMVector3GreaterOrEqual(V1, V2);
}

//------------------------------------------------------------------------------

inline std::uint32_t XM_CALLCONV vec3GreaterOrEqualR(fvec V1, fvec V2) noexcept
{
    return DirectX::XMVector3GreaterOrEqualR(V1, V2);
}

//------------------------------------------------------------------------------

inline bool XM_CALLCONV vec3Less(fvec V1, fvec V2) noexcept
{
    return DirectX::XMVector3Less(V1, V2);
}

//------------------------------------------------------------------------------

inline bool XM_CALLCONV vec3LessOrEqual(fvec V1, fvec V2) noexcept
{
    return DirectX::XMVector3LessOrEqual(V1, V2);
}

//------------------------------------------------------------------------------

inline bool XM_CALLCONV vec3InBounds(fvec V, fvec Bounds) noexcept
{
    return DirectX::XMVector3InBounds(V, Bounds);
}

//------------------------------------------------------------------------------

inline bool XM_CALLCONV vec3IsNaN(fvec V) noexcept
{
    return DirectX::XMVector3IsNaN(V);
}

//------------------------------------------------------------------------------

inline bool XM_CALLCONV vec3IsInfinite(fvec V) noexcept
{
    return DirectX::XMVector3IsInfinite(V);
}

//------------------------------------------------------------------------------
// Computation operations
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------

inline vec XM_CALLCONV vec3Dot(fvec V1, fvec V2) noexcept
{
    return DirectX::XMVector3Dot(V1, V2);
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV vec3Cross(fvec V1, fvec V2) noexcept
{
    return DirectX::XMVector3Cross(V1, V2);
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV vec3LengthSq(fvec V) noexcept
{
    return DirectX::XMVector3LengthSq(V);
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV vec3ReciprocalLengthEst(fvec V) noexcept
{
    return DirectX::XMVector3ReciprocalLengthEst(V);
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV vec3ReciprocalLength(fvec V) noexcept
{
    return DirectX::XMVector3ReciprocalLength(V);
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV vec3LengthEst(fvec V) noexcept
{
    return DirectX::XMVector3LengthEst(V);
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV vec3Length(fvec V) noexcept
{
    return DirectX::XMVector3Length(V);
}

//------------------------------------------------------------------------------
// XMVector3NormalizeEst uses a reciprocal estimate and
// returns QNaN on zero and infinite vectors.

inline vec XM_CALLCONV vec3NormalizeEst(fvec V) noexcept
{
    return DirectX::XMVector3NormalizeEst(V);
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV vec3Normalize(fvec V) noexcept
{
    return DirectX::XMVector3Normalize(V);
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV vec3ClampLength(fvec V, float LengthMin, float LengthMax) noexcept
{
    return DirectX::XMVector3ClampLength(V, LengthMin, LengthMax);
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV vec3ClampLengthV(fvec V, fvec LengthMin, fvec LengthMax) noexcept
{
    return DirectX::XMVector3ClampLengthV(V, LengthMin, LengthMax);
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV vec3Reflect(fvec Incident, fvec Normal) noexcept
{
    return DirectX::XMVector3Reflect(Incident, Normal);
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV vec3Refract(fvec Incident, fvec Normal, float RefractionIndex) noexcept
{
    return DirectX::XMVector3Refract(Incident, Normal, RefractionIndex);
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV vec3RefractV(fvec Incident, fvec Normal, fvec RefractionIndex) noexcept
{
    return DirectX::XMVector3RefractV(Incident, Normal, RefractionIndex);
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV vec3Orthogonal(fvec V) noexcept
{
    return DirectX::XMVector3Orthogonal(V);
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV vec3AngleBetweenNormalsEst(fvec N1, fvec N2) noexcept
{
    return DirectX::XMVector3AngleBetweenNormalsEst(N1, N2);
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV vec3AngleBetweenNormals(fvec N1, fvec N2) noexcept
{
    return DirectX::XMVector3AngleBetweenNormals(N1, N2);
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV vec3AngleBetweenVectors(fvec V1, fvec V2) noexcept
{
    return DirectX::XMVector3AngleBetweenVectors(V1, V2);
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV vec3LinePointDistance(fvec LinePoint1, fvec LinePoint2, fvec Point) noexcept
{
    return DirectX::XMVector3LinePointDistance(LinePoint1, LinePoint2, Point);
}

//------------------------------------------------------------------------------

inline void XM_CALLCONV vec3ComponentsFromNormal(vec* pParallel, vec* pPerpendicular, fvec V, fvec Normal) noexcept
{
    DirectX::XMVector3ComponentsFromNormal(pParallel, pPerpendicular, V, Normal);
}

//------------------------------------------------------------------------------
// Transform a vector using a rotation expressed as a unit quaternion

inline vec XM_CALLCONV vec3Rotate(fvec V, fvec RotationQuaternion) noexcept
{
    return DirectX::XMVector3Rotate(V, RotationQuaternion);
}

//------------------------------------------------------------------------------
// Transform a vector using the inverse of a rotation expressed as a unit quaternion

inline vec XM_CALLCONV vec3InverseRotate(fvec V, fvec RotationQuaternion) noexcept
{
    return DirectX::XMVector3InverseRotate(V, RotationQuaternion);
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV vec3Transform(fvec V, fmat M) noexcept
{
    return DirectX::XMVector3Transform(V, M);
}

//------------------------------------------------------------------------------

inline float4* XM_CALLCONV vec3TransformStream(float4* pOutputStream, std::size_t OutputStride, const float3* pInputStream, std::size_t InputStride, std::size_t VectorCount, fmat M) noexcept
{
    return DirectX::XMVector3TransformStream(pOutputStream, OutputStride, pInputStream, InputStride, VectorCount, M);
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV vec3TransformCoord(fvec V, fmat M) noexcept
{
    return DirectX::XMVector3TransformCoord(V, M);
}

//------------------------------------------------------------------------------

inline float3* XM_CALLCONV vec3TransformCoordStream(float3* pOutputStream, std::size_t OutputStride, const float3* pInputStream, std::size_t InputStride, std::size_t VectorCount, fmat M) noexcept
{
    return DirectX::XMVector3TransformCoordStream(pOutputStream, OutputStride, pInputStream, InputStride, VectorCount, M);
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV vec3TransformNormal(fvec V, fmat M) noexcept
{
    return DirectX::XMVector3TransformNormal(V, M);
}

//------------------------------------------------------------------------------

inline float3* XM_CALLCONV vec3TransformNormalStream(float3* pOutputStream, std::size_t OutputStride, const float3* pInputStream, std::size_t InputStride, std::size_t VectorCount, fmat M) noexcept
{
    return DirectX::XMVector3TransformNormalStream(pOutputStream, OutputStride, pInputStream, InputStride, VectorCount, M);
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV vec3Project(fvec V, float ViewportX, float ViewportY, float ViewportWidth, float ViewportHeight, float ViewportMinZ, float ViewportMaxZ, fmat Projection, cmat View, cmat World) noexcept
{
    return DirectX::XMVector3Project(V, ViewportX, ViewportY, ViewportWidth, ViewportHeight, ViewportMinZ, ViewportMaxZ, Projection, View, World);
}

//------------------------------------------------------------------------------

inline float3* XM_CALLCONV vec3ProjectStream(float3* pOutputStream, std::size_t OutputStride, const float3* pInputStream, std::size_t InputStride, std::size_t VectorCount, float ViewportX, float ViewportY, float ViewportWidth, float ViewportHeight, float ViewportMinZ, float ViewportMaxZ, fmat Projection, cmat View, cmat World) noexcept
{
    return DirectX::XMVector3ProjectStream(pOutputStream, OutputStride, pInputStream, InputStride, VectorCount, ViewportX, ViewportY, ViewportWidth, ViewportHeight, ViewportMinZ, ViewportMaxZ, Projection, View, World);
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV vec3Unproject(fvec V, float ViewportX, float ViewportY, float ViewportWidth, float ViewportHeight, float ViewportMinZ, float ViewportMaxZ, fmat Projection, cmat View, cmat World) noexcept
{
    return DirectX::XMVector3Unproject(V, ViewportX, ViewportY, ViewportWidth, ViewportHeight, ViewportMinZ, ViewportMaxZ, Projection, View, World);
}

//------------------------------------------------------------------------------

inline float3* XM_CALLCONV vec3UnprojectStream(float3* pOutputStream, std::size_t OutputStride, const float3* pInputStream, std::size_t InputStride, std::size_t VectorCount, float ViewportX, float ViewportY, float ViewportWidth, float ViewportHeight, float ViewportMinZ, float ViewportMaxZ, fmat Projection, cmat View, cmat World) noexcept
{
    return DirectX::XMVector3UnprojectStream(pOutputStream, OutputStride, pInputStream, InputStride, VectorCount, ViewportX, ViewportY, ViewportWidth, ViewportHeight, ViewportMinZ, ViewportMaxZ, Projection, View, World);
}

/****************************************************************************
 *
 * 4D Vector
 *
 ****************************************************************************/

//------------------------------------------------------------------------------
// Comparison operations
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------

inline bool XM_CALLCONV vec4Equal(fvec V1, fvec V2) noexcept
{
    return DirectX::XMVector4Equal(V1, V2);
}

//------------------------------------------------------------------------------

inline std::uint32_t XM_CALLCONV vec4EqualR(fvec V1, fvec V2) noexcept
{
    return DirectX::XMVector4EqualR(V1, V2);
}

//------------------------------------------------------------------------------

inline bool XM_CALLCONV vec4EqualInt(fvec V1, fvec V2) noexcept
{
    return DirectX::XMVector4EqualInt(V1, V2);
}

//------------------------------------------------------------------------------

inline std::uint32_t XM_CALLCONV vec4EqualIntR(fvec V1, fvec V2) noexcept
{
    return DirectX::XMVector4EqualIntR(V1, V2);
}

inline bool XM_CALLCONV vec4NearEqual(fvec V1, fvec V2, fvec Epsilon) noexcept
{
    return DirectX::XMVector4NearEqual(V1, V2, Epsilon);
}

//------------------------------------------------------------------------------

inline bool XM_CALLCONV vec4NotEqual(fvec V1, fvec V2) noexcept
{
    return DirectX::XMVector4NotEqual(V1, V2);
}

//------------------------------------------------------------------------------

inline bool XM_CALLCONV vec4NotEqualInt(fvec V1, fvec V2) noexcept
{
    return DirectX::XMVector4NotEqualInt(V1, V2);
}

//------------------------------------------------------------------------------

inline bool XM_CALLCONV vec4Greater(fvec V1, fvec V2) noexcept
{
    return DirectX::XMVector4Greater(V1, V2);
}

//------------------------------------------------------------------------------

inline std::uint32_t XM_CALLCONV vec4GreaterR(fvec V1, fvec V2) noexcept
{
    return DirectX::XMVector4GreaterR(V1, V2);
}

//------------------------------------------------------------------------------

inline bool XM_CALLCONV vec4GreaterOrEqual(fvec V1, fvec V2) noexcept
{
    return DirectX::XMVector4GreaterOrEqual(V1, V2);
}

//------------------------------------------------------------------------------

inline std::uint32_t XM_CALLCONV vec4GreaterOrEqualR(fvec V1, fvec V2) noexcept
{
    return DirectX::XMVector4GreaterOrEqualR(V1, V2);
}

//------------------------------------------------------------------------------

inline bool XM_CALLCONV vec4Less(fvec V1, fvec V2) noexcept
{
    return DirectX::XMVector4Less(V1, V2);
}

//------------------------------------------------------------------------------

inline bool XM_CALLCONV vec4LessOrEqual(fvec V1, fvec V2) noexcept
{
    return DirectX::XMVector4LessOrEqual(V1, V2);
}

//------------------------------------------------------------------------------

inline bool XM_CALLCONV vec4InBounds(fvec V, fvec Bounds) noexcept
{
    return DirectX::XMVector4InBounds(V, Bounds);
}

//------------------------------------------------------------------------------

inline bool XM_CALLCONV vec4IsNaN(fvec V) noexcept
{
    return DirectX::XMVector4IsNaN(V);
}

//------------------------------------------------------------------------------

inline bool XM_CALLCONV vec4IsInfinite(fvec V) noexcept
{
    return DirectX::XMVector4IsInfinite(V);
}

//------------------------------------------------------------------------------
// Computation operations
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------

inline vec XM_CALLCONV vec4Dot(fvec V1, fvec V2) noexcept
{
    return DirectX::XMVector4Dot(V1, V2);
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV vec4Cross(fvec V1, fvec V2, fvec V3) noexcept
{
    return DirectX::XMVector4Cross(V1, V2, V3);
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV vec4LengthSq(fvec V) noexcept
{
    return DirectX::XMVector4LengthSq(V);
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV vec4ReciprocalLengthEst(fvec V) noexcept
{
    return DirectX::XMVector4ReciprocalLengthEst(V);
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV vec4ReciprocalLength(fvec V) noexcept
{
    return DirectX::XMVector4ReciprocalLength(V);
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV vec4LengthEst(fvec V) noexcept
{
    return DirectX::XMVector4LengthEst(V);
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV vec4Length(fvec V) noexcept
{
    return DirectX::XMVector4Length(V);
}

//------------------------------------------------------------------------------
// XMVector4NormalizeEst uses a reciprocal estimate and
// returns QNaN on zero and infinite vectors.

inline vec XM_CALLCONV vec4NormalizeEst(fvec V) noexcept
{
    return DirectX::XMVector4NormalizeEst(V);
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV vec4Normalize(fvec V) noexcept
{
    return DirectX::XMVector4Normalize(V);
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV vec4ClampLength(fvec V, float LengthMin, float LengthMax) noexcept
{
    return DirectX::XMVector4ClampLength(V, LengthMin, LengthMax);
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV vec4ClampLengthV(fvec V, fvec LengthMin, fvec LengthMax) noexcept
{
    return DirectX::XMVector4ClampLengthV(V, LengthMin, LengthMax);
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV vec4Reflect(fvec Incident, fvec Normal) noexcept
{
    return DirectX::XMVector4Reflect(Incident, Normal);
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV vec4Refract(fvec Incident, fvec Normal, float RefractionIndex) noexcept
{
    return DirectX::XMVector4Refract(Incident, Normal, RefractionIndex);
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV vec4RefractV(fvec Incident, fvec Normal, fvec RefractionIndex) noexcept
{
    return DirectX::XMVector4RefractV(Incident, Normal, RefractionIndex);
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV vec4Orthogonal(fvec V) noexcept
{
    return DirectX::XMVector4Orthogonal(V);
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV vec4AngleBetweenNormalsEst(fvec N1, fvec N2) noexcept
{
    return DirectX::XMVector4AngleBetweenNormalsEst(N1, N2);
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV vec4AngleBetweenNormals(fvec N1, fvec N2) noexcept
{
    return DirectX::XMVector4AngleBetweenNormals(N1, N2);
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV vec4AngleBetweenVectors(fvec V1, fvec V2) noexcept
{
    return DirectX::XMVector4AngleBetweenVectors(V1, V2);
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV vec4Transform(fvec V, fmat M) noexcept
{
    return DirectX::XMVector4Transform(V, M);
}

//------------------------------------------------------------------------------
inline float4* XM_CALLCONV vec4TransformStream(float4* pOutputStream, std::size_t OutputStride, const float4* pInputStream, std::size_t InputStride, std::size_t VectorCount, fmat M) noexcept
{
    return DirectX::XMVector4TransformStream(pOutputStream, OutputStride, pInputStream, InputStride, VectorCount, M);
}

}
//NOLINTEND(readability-identifier-naming)
