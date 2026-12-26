module;

#include <DirectXMath.h>

export module suffer.math:misc;

import std;

import :types;

//NOLINTBEGIN(readability-identifier-naming)
export namespace suffer::math {

//-------------------------------------------------------------------------------------
// DirectXMathMisc.inl -- SIMD C++ Math library
//
// Copyright (c) Microsoft Corporation.
// Licensed under the MIT License.
//
// https://go.microsoft.com/fwlink/?LinkID=615560
//-------------------------------------------------------------------------------------

/****************************************************************************
 *
 * Quaternion
 *
 ****************************************************************************/

 //------------------------------------------------------------------------------
 // Comparison operations
 //------------------------------------------------------------------------------

 //------------------------------------------------------------------------------

inline bool XM_CALLCONV quatEqual(fvec Q1, fvec Q2) noexcept
{
    return DirectX::XMQuaternionEqual(Q1, Q2);
}

//------------------------------------------------------------------------------

inline bool XM_CALLCONV quatNotEqual(fvec Q1, fvec Q2) noexcept
{
    return DirectX::XMQuaternionNotEqual(Q1, Q2);
}

//------------------------------------------------------------------------------

inline bool XM_CALLCONV quatIsNaN(fvec Q) noexcept
{
    return DirectX::XMQuaternionIsNaN(Q);
}

//------------------------------------------------------------------------------

inline bool XM_CALLCONV quatIsInfinite(fvec Q) noexcept
{
    return DirectX::XMQuaternionIsInfinite(Q);
}

//------------------------------------------------------------------------------

inline bool XM_CALLCONV quatIsIdentity(fvec Q) noexcept
{
    return DirectX::XMQuaternionIsIdentity(Q);
}

//------------------------------------------------------------------------------
// Computation operations
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------

inline vec XM_CALLCONV quatDot(fvec Q1, fvec Q2) noexcept
{
    return DirectX::XMQuaternionDot(Q1, Q2);
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV quatMultiply(fvec Q1, fvec Q2) noexcept
{
    return DirectX::XMQuaternionMultiply(Q1, Q2);
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV quatLengthSq(fvec Q) noexcept
{
    return DirectX::XMQuaternionLengthSq(Q);
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV quatReciprocalLength(fvec Q) noexcept
{
    return DirectX::XMQuaternionReciprocalLength(Q);
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV quatLength(fvec Q) noexcept
{
    return DirectX::XMQuaternionLength(Q);
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV quatNormalizeEst(fvec Q) noexcept
{
    return DirectX::XMQuaternionNormalizeEst(Q);
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV quatNormalize(fvec Q) noexcept
{
    return DirectX::XMQuaternionNormalize(Q);
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV quatConjugate(fvec Q) noexcept
{
    return DirectX::XMQuaternionConjugate(Q);
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV quatInverse(fvec Q) noexcept
{
    return DirectX::XMQuaternionInverse(Q);
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV quatLn(fvec Q) noexcept
{
    return DirectX::XMQuaternionLn(Q);
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV quatExp(fvec Q) noexcept
{
    return DirectX::XMQuaternionExp(Q);
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV quatSlerp(fvec Q0, fvec Q1, float t) noexcept
{
    return DirectX::XMQuaternionSlerp(Q0, Q1, t);
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV quatSlerpV(fvec Q0, fvec Q1, fvec T) noexcept
{
    return DirectX::XMQuaternionSlerpV(Q0, Q1, T);
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV quatSquad(fvec Q0, fvec Q1, fvec Q2, gvec Q3, float t) noexcept
{
    return DirectX::XMQuaternionSquad(Q0, Q1, Q2, Q3, t);
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV quatSquadV(fvec Q0, fvec Q1, fvec Q2, gvec Q3, hvec T) noexcept
{
    return DirectX::XMQuaternionSquadV(Q0, Q1, Q2, Q3, T);
}

//------------------------------------------------------------------------------
inline void XM_CALLCONV quatSquadSetup(vec* pA, vec* pB, vec* pC, fvec Q0, fvec Q1, fvec Q2, gvec Q3) noexcept
{
    return DirectX::XMQuaternionSquadSetup(pA, pB, pC, Q0, Q1, Q2, Q3);
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV quatBaryCentric(fvec Q0, fvec Q1, fvec Q2, float f, float g) noexcept
{
    return DirectX::XMQuaternionBaryCentric(Q0, Q1, Q2, f, g);
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV quatBaryCentricV(fvec Q0, fvec Q1, fvec Q2, gvec F, hvec G) noexcept
{
    return DirectX::XMQuaternionBaryCentricV(Q0, Q1, Q2, F, G);
}

//------------------------------------------------------------------------------
// Transformation operations
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------

inline vec XM_CALLCONV quatIdentity() noexcept
{
    return DirectX::XMQuaternionIdentity();
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV quatRotationRollPitchYaw(float Pitch, float Yaw, float Roll) noexcept
{
    return DirectX::XMQuaternionRotationRollPitchYaw(Pitch, Yaw, Roll);
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV quatRotationRollPitchYawFromVector(fvec Angles) noexcept // <Pitch, Yaw, Roll, 0>
{
    return DirectX::XMQuaternionRotationRollPitchYawFromVector(Angles);
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV quatRotationNormal(fvec NormalAxis, float Angle) noexcept
{
    return DirectX::XMQuaternionRotationNormal(NormalAxis, Angle);
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV quatRotationAxis(fvec Axis, float Angle) noexcept
{
    return DirectX::XMQuaternionRotationAxis(Axis, Angle);
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV quatRotationMatrix(fmat M) noexcept
{
    return DirectX::XMQuaternionRotationMatrix(M);
}

//------------------------------------------------------------------------------
// Conversion operations
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
inline void XM_CALLCONV quatToAxisAngle(vec* pAxis, float* pAngle, fvec Q) noexcept
{
    return DirectX::XMQuaternionToAxisAngle(pAxis, pAngle, Q);
}

/****************************************************************************
 *
 * Plane
 *
 ****************************************************************************/

 //------------------------------------------------------------------------------
 // Comparison operations
 //------------------------------------------------------------------------------

 //------------------------------------------------------------------------------

inline bool XM_CALLCONV planeEqual(fvec P1, fvec P2) noexcept
{
    return DirectX::XMPlaneEqual(P1, P2);
}

//------------------------------------------------------------------------------

inline bool XM_CALLCONV planeNearEqual(fvec P1, fvec P2, fvec Epsilon) noexcept
{
    return DirectX::XMPlaneNearEqual(P1, P2, Epsilon);
}

//------------------------------------------------------------------------------

inline bool XM_CALLCONV planeNotEqual(fvec P1, fvec P2) noexcept
{
    return DirectX::XMPlaneNotEqual(P1, P2);
}

//------------------------------------------------------------------------------

inline bool XM_CALLCONV planeIsNaN(fvec P) noexcept
{
    return DirectX::XMPlaneIsNaN(P);
}

//------------------------------------------------------------------------------

inline bool XM_CALLCONV planeIsInfinite(fvec P) noexcept
{
    return DirectX::XMPlaneIsInfinite(P);
}

//------------------------------------------------------------------------------
// Computation operations
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------

inline vec XM_CALLCONV planeDot(fvec P, fvec V) noexcept
{
    return DirectX::XMPlaneDot(P, V);
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV planeDotCoord(fvec P, fvec V) noexcept
{
    return DirectX::XMPlaneDotCoord(P, V);
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV planeDotNormal(fvec P, fvec V) noexcept
{
    return DirectX::XMPlaneDotNormal(P, V);
}

//------------------------------------------------------------------------------
// XMPlaneNormalizeEst uses a reciprocal estimate and
// returns QNaN on zero and infinite vectors.

inline vec XM_CALLCONV planeNormalizeEst(fvec P) noexcept
{
    return DirectX::XMPlaneNormalizeEst(P);
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV planeNormalize(fvec P) noexcept
{
    return DirectX::XMPlaneNormalize(P);
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV planeIntersectLine(fvec P, fvec LinePoint1, fvec LinePoint2) noexcept
{
    return DirectX::XMPlaneIntersectLine(P, LinePoint1, LinePoint2);
}

//------------------------------------------------------------------------------
inline void XM_CALLCONV planeIntersectPlane(vec* pLinePoint1, vec* pLinePoint2, fvec P1, fvec P2) noexcept
{
    return DirectX::XMPlaneIntersectPlane(pLinePoint1, pLinePoint2, P1, P2);
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV planeTransform(fvec P, fmat ITM) noexcept
{
    return DirectX::XMPlaneTransform(P, ITM);
}

//------------------------------------------------------------------------------
inline float4* XM_CALLCONV planeTransformStream(float4* pOutputStream, std::size_t OutputStride, const float4* pInputStream, std::size_t InputStride, std::size_t PlaneCount, fmat ITM) noexcept
{
    return DirectX::XMPlaneTransformStream(pOutputStream, OutputStride, pInputStream, InputStride, PlaneCount, ITM);
}

//------------------------------------------------------------------------------
// Conversion operations
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------

inline vec XM_CALLCONV planeFromPointNormal(fvec Point, fvec Normal) noexcept
{
    return DirectX::XMPlaneFromPointNormal(Point, Normal);
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV planeFromPoints(fvec Point1, fvec Point2, fvec Point3) noexcept
{
    return DirectX::XMPlaneFromPoints(Point1, Point2, Point3);
}

/****************************************************************************
 *
 * Color
 *
 ****************************************************************************/

 //------------------------------------------------------------------------------
 // Comparison operations
 //------------------------------------------------------------------------------

 //------------------------------------------------------------------------------

inline bool XM_CALLCONV colorEqual(fvec C1, fvec C2) noexcept
{
    return DirectX::XMColorEqual(C1, C2);
}

//------------------------------------------------------------------------------

inline bool XM_CALLCONV colorNotEqual(fvec C1, fvec C2) noexcept
{
    return DirectX::XMColorNotEqual(C1, C2);
}

//------------------------------------------------------------------------------

inline bool XM_CALLCONV colorGreater(fvec C1, fvec C2) noexcept
{
    return DirectX::XMColorGreater(C1, C2);
}

//------------------------------------------------------------------------------

inline bool XM_CALLCONV colorGreaterOrEqual(fvec C1, fvec C2) noexcept
{
    return DirectX::XMColorGreaterOrEqual(C1, C2);
}

//------------------------------------------------------------------------------

inline bool XM_CALLCONV colorLess(fvec C1, fvec C2) noexcept
{
    return DirectX::XMColorLess(C1, C2);
}

//------------------------------------------------------------------------------

inline bool XM_CALLCONV colorLessOrEqual(fvec C1, fvec C2) noexcept
{
    return DirectX::XMColorLessOrEqual(C1, C2);
}

//------------------------------------------------------------------------------

inline bool XM_CALLCONV colorIsNaN(fvec C) noexcept
{
    return DirectX::XMColorIsNaN(C);
}

//------------------------------------------------------------------------------

inline bool XM_CALLCONV colorIsInfinite(fvec C) noexcept
{
    return DirectX::XMColorIsInfinite(C);
}

//------------------------------------------------------------------------------
// Computation operations
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------

inline vec XM_CALLCONV colorNegative(fvec vColor) noexcept
{
    return DirectX::XMColorNegative(vColor);
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV colorModulate(fvec C1, fvec C2) noexcept
{
    return DirectX::XMColorModulate(C1, C2);
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV colorAdjustSaturation(fvec vColor, float fSaturation) noexcept
{
    return DirectX::XMColorAdjustSaturation(vColor, fSaturation);
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV colorAdjustContrast(fvec vColor, float fContrast) noexcept
{
    return DirectX::XMColorAdjustContrast(vColor, fContrast);
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV colorRGBToHSL(fvec rgb) noexcept
{
    return DirectX::XMColorRGBToHSL(rgb);
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV colorHSLToRGB(fvec hsl) noexcept
{
    return DirectX::XMColorHSLToRGB(hsl);
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV colorRGBToHSV(fvec rgb) noexcept
{
    return DirectX::XMColorRGBToHSV(rgb);
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV colorHSVToRGB(fvec hsv) noexcept
{
    return DirectX::XMColorHSVToRGB(hsv);
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV colorRGBToYUV(fvec rgb) noexcept
{
    return DirectX::XMColorRGBToYUV(rgb);
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV colorYUVToRGB(fvec yuv) noexcept
{
    return DirectX::XMColorYUVToRGB(yuv);
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV colorRGBToYUV_HD(fvec rgb) noexcept
{
    return DirectX::XMColorRGBToYUV_HD(rgb);
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV colorYUVToRGB_HD(fvec yuv) noexcept
{
    return DirectX::XMColorYUVToRGB_HD(yuv);
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV colorRGBToYUV_UHD(fvec rgb) noexcept
{
    return DirectX::XMColorRGBToYUV_UHD(rgb);
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV colorYUVToRGB_UHD(fvec yuv) noexcept
{
    return DirectX::XMColorYUVToRGB_UHD(yuv);
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV colorRGBToXYZ(fvec rgb) noexcept
{
    return DirectX::XMColorRGBToXYZ(rgb);
}

inline vec XM_CALLCONV colorXYZToRGB(fvec xyz) noexcept
{
    return DirectX::XMColorXYZToRGB(xyz);
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV colorXYZToSRGB(fvec xyz) noexcept
{
    return DirectX::XMColorXYZToSRGB(xyz);
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV colorSRGBToXYZ(fvec srgb) noexcept
{
    return DirectX::XMColorSRGBToXYZ(srgb);
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV colorRGBToSRGB(fvec rgb) noexcept
{
    return DirectX::XMColorRGBToSRGB(rgb);
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV colorSRGBToRGB(fvec srgb) noexcept
{
    return DirectX::XMColorSRGBToRGB(srgb);
}

/****************************************************************************
 *
 * Miscellaneous
 *
 ****************************************************************************/

 //------------------------------------------------------------------------------

inline bool verifyCPUSupport() noexcept
{
    return DirectX::XMVerifyCPUSupport();
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV fresnelTerm(fvec CosIncidentAngle, fvec RefractionIndex) noexcept
{
    return DirectX::XMFresnelTerm(CosIncidentAngle, RefractionIndex);
}

//------------------------------------------------------------------------------

inline bool scalarNearEqual(float S1, float S2, float Epsilon) noexcept
{
    return DirectX::XMScalarNearEqual(S1, S2, Epsilon);
}

//------------------------------------------------------------------------------
// Modulo the range of the given angle such that -XM_PI <= Angle < XM_PI
inline float scalarModAngle(float Angle) noexcept
{
    return DirectX::XMScalarModAngle(Angle);
}

//------------------------------------------------------------------------------

inline float scalarSin(float Value) noexcept
{
    return DirectX::XMScalarSin(Value);
}

//------------------------------------------------------------------------------

inline float scalarSinEst(float Value) noexcept
{
    return DirectX::XMScalarSinEst(Value);
}

//------------------------------------------------------------------------------

inline float scalarCos(float Value) noexcept
{
    return DirectX::XMScalarCos(Value);
}

//------------------------------------------------------------------------------

inline float scalarCosEst(float Value) noexcept
{
    return DirectX::XMScalarCosEst(Value);
}

//------------------------------------------------------------------------------

inline void scalarSinCos(float* pSin, float* pCos, float Value) noexcept
{
    return DirectX::XMScalarSinCos(pSin, pCos, Value);
}

//------------------------------------------------------------------------------

inline void scalarSinCosEst(float* pSin, float* pCos, float Value) noexcept
{
    return DirectX::XMScalarSinCosEst(pSin, pCos, Value);
}

//------------------------------------------------------------------------------

inline float scalarASin(float Value) noexcept
{
    return DirectX::XMScalarASin(Value);
}

//------------------------------------------------------------------------------

inline float scalarASinEst(float Value) noexcept
{
    return DirectX::XMScalarASinEst(Value);
}

//------------------------------------------------------------------------------

inline float scalarACos(float Value) noexcept
{
    return DirectX::XMScalarACos(Value);
}

//------------------------------------------------------------------------------

inline float scalarACosEst(float Value) noexcept
{
    return DirectX::XMScalarACosEst(Value);
}

}
//NOLINTEND(readability-identifier-naming)
