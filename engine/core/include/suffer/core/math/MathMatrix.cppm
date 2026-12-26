module;

#include <DirectXMath.h>

export module suffer.math:matrix;

import :types;

//NOLINTBEGIN(readability-identifier-naming)
export namespace suffer::math {

//-------------------------------------------------------------------------------------
// DirectXMathMatrix.inl -- SIMD C++ Math library
//
// Copyright (c) Microsoft Corporation.
// Licensed under the MIT License.
//
// https://go.microsoft.com/fwlink/?LinkID=615560
//-------------------------------------------------------------------------------------

/****************************************************************************
 *
 * Matrix
 *
 ****************************************************************************/

//------------------------------------------------------------------------------
// Comparison operations
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------

// Return true if any entry in the matrix is NaN
inline bool XM_CALLCONV matIsNaN(fmat M) noexcept
{
    return DirectX::XMMatrixIsNaN(M);
}

//------------------------------------------------------------------------------

// Return true if any entry in the matrix is +/-INF
inline bool XM_CALLCONV matIsInfinite(fmat M) noexcept
{
    return DirectX::XMMatrixIsInfinite(M);
}

//------------------------------------------------------------------------------

// Return true if the XMMatrix is equal to identity
inline bool XM_CALLCONV matIsIdentity(fmat M) noexcept
{
    return DirectX::XMMatrixIsIdentity(M);
}

//------------------------------------------------------------------------------
// Computation operations
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Perform a 4x4 matrix multiply by a 4x4 matrix
inline mat XM_CALLCONV matMultiply(fmat M1, cmat M2) noexcept
{
    return DirectX::XMMatrixMultiply(M1, M2);
}

//------------------------------------------------------------------------------

inline mat XM_CALLCONV matMultiplyTranspose(fmat M1, cmat M2) noexcept
{
    return DirectX::XMMatrixMultiplyTranspose(M1, M2);
}

//------------------------------------------------------------------------------

inline mat XM_CALLCONV matTranspose(fmat M) noexcept
{
    return DirectX::XMMatrixTranspose(M);
}

//------------------------------------------------------------------------------
// Return the inverse and the determinant of a 4x4 matrix
inline mat XM_CALLCONV matInverse(vec* pDeterminant, fmat M) noexcept
{
    return DirectX::XMMatrixInverse(pDeterminant, M);
}

//------------------------------------------------------------------------------

inline mat XM_CALLCONV matVectorTensorProduct(fvec V1, fvec V2) noexcept
{
    return DirectX::XMMatrixVectorTensorProduct(V1, V2);
}

//------------------------------------------------------------------------------

inline vec XM_CALLCONV matDeterminant(fmat M) noexcept
{
    return DirectX::XMMatrixDeterminant(M);
}

inline bool XM_CALLCONV matDecompose(vec* outScale, vec* outRotQuat, vec* outTrans, fmat M) noexcept
{
    return DirectX::XMMatrixDecompose(outScale, outRotQuat, outTrans, M);
}

//------------------------------------------------------------------------------
// Transformation operations
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------

inline mat XM_CALLCONV matIdentity() noexcept
{
    return DirectX::XMMatrixIdentity();
}

//------------------------------------------------------------------------------

inline mat XM_CALLCONV matSet(float m00, float m01, float m02, float m03, float m10, float m11, float m12, float m13, float m20, float m21, float m22, float m23, float m30, float m31, float m32, float m33) noexcept
{
    return DirectX::XMMatrixSet(m00, m01, m02, m03, m10, m11, m12, m13, m20, m21, m22, m23, m30, m31, m32, m33);
}

//------------------------------------------------------------------------------

inline mat XM_CALLCONV matTranslation(float OffsetX, float OffsetY, float OffsetZ) noexcept
{
    return DirectX::XMMatrixTranslation(OffsetX, OffsetY, OffsetZ);
}

//------------------------------------------------------------------------------

inline mat XM_CALLCONV matTranslationFromVector(fvec Offset) noexcept
{
    return DirectX::XMMatrixTranslationFromVector(Offset);
}

//------------------------------------------------------------------------------

inline mat XM_CALLCONV matScaling(float ScaleX, float ScaleY, float ScaleZ) noexcept
{
    return DirectX::XMMatrixScaling(ScaleX, ScaleY, ScaleZ);
}

//------------------------------------------------------------------------------

inline mat XM_CALLCONV matScalingFromVector(fvec Scale) noexcept
{
    return DirectX::XMMatrixScalingFromVector(Scale);
}

//------------------------------------------------------------------------------

inline mat XM_CALLCONV matRotationX(float Angle) noexcept
{
    return DirectX::XMMatrixRotationX(Angle);
}

//------------------------------------------------------------------------------

inline mat XM_CALLCONV matRotationY(float Angle) noexcept
{
    return DirectX::XMMatrixRotationY(Angle);
}

//------------------------------------------------------------------------------

inline mat XM_CALLCONV matRotationZ(float Angle) noexcept
{
    return DirectX::XMMatrixRotationZ(Angle);
}

//------------------------------------------------------------------------------

inline mat XM_CALLCONV matRotationRollPitchYaw(float Pitch, float Yaw, float Roll) noexcept
{
    return DirectX::XMMatrixRotationRollPitchYaw(Pitch, Yaw, Roll);
}

//------------------------------------------------------------------------------

inline mat XM_CALLCONV matRotationRollPitchYawFromVector(fvec Angles) noexcept
{
    return DirectX::XMMatrixRotationRollPitchYawFromVector(Angles);
}

//------------------------------------------------------------------------------

inline mat XM_CALLCONV matRotationNormal(fvec NormalAxis, float Angle) noexcept
{
    return DirectX::XMMatrixRotationNormal(NormalAxis, Angle);
}

//------------------------------------------------------------------------------

inline mat XM_CALLCONV matRotationAxis(fvec Axis, float Angle) noexcept
{
    return DirectX::XMMatrixRotationAxis(Axis, Angle);
}

//------------------------------------------------------------------------------

inline mat XM_CALLCONV matRotationQuaternion(fvec Quaternion) noexcept
{
    return DirectX::XMMatrixRotationQuaternion(Quaternion);
}

//------------------------------------------------------------------------------

inline mat XM_CALLCONV matTransformation2D(fvec ScalingOrigin, float ScalingOrientation, fvec Scaling, fvec RotationOrigin, float Rotation, gvec Translation) noexcept
{
    return DirectX::XMMatrixTransformation2D(ScalingOrigin, ScalingOrientation, Scaling, RotationOrigin, Rotation, Translation);
}

//------------------------------------------------------------------------------

inline mat XM_CALLCONV matTransformation(fvec ScalingOrigin, fvec ScalingOrientationQuaternion, fvec Scaling, gvec RotationOrigin, hvec RotationQuaternion, hvec Translation) noexcept
{
    return DirectX::XMMatrixTransformation(ScalingOrigin, ScalingOrientationQuaternion, Scaling, RotationOrigin, RotationQuaternion, Translation);
}

//------------------------------------------------------------------------------

inline mat XM_CALLCONV matAffineTransformation2D(fvec Scaling, fvec RotationOrigin, float Rotation, fvec Translation) noexcept
{
    return DirectX::XMMatrixAffineTransformation2D(Scaling, RotationOrigin, Rotation, Translation);
}

//------------------------------------------------------------------------------

inline mat XM_CALLCONV matAffineTransformation(fvec Scaling, fvec RotationOrigin, fvec RotationQuaternion, gvec Translation) noexcept
{
    return DirectX::XMMatrixAffineTransformation(Scaling, RotationOrigin, RotationQuaternion, Translation);
}

//------------------------------------------------------------------------------

inline mat XM_CALLCONV matReflect(fvec ReflectionPlane) noexcept
{
    return DirectX::XMMatrixReflect(ReflectionPlane);
}

//------------------------------------------------------------------------------

inline mat XM_CALLCONV matShadow(fvec ShadowPlane, fvec LightPosition) noexcept
{
    return DirectX::XMMatrixShadow(ShadowPlane, LightPosition);
}

//------------------------------------------------------------------------------
// View and projection initialization operations
//------------------------------------------------------------------------------

inline mat XM_CALLCONV matLookAtLH(fvec EyePosition, fvec FocusPosition, fvec UpDirection) noexcept
{
    return DirectX::XMMatrixLookAtLH(EyePosition, FocusPosition, UpDirection);
}

//------------------------------------------------------------------------------

inline mat XM_CALLCONV matLookAtRH(fvec EyePosition, fvec FocusPosition, fvec UpDirection) noexcept
{
    return DirectX::XMMatrixLookAtRH(EyePosition, FocusPosition, UpDirection);
}

//------------------------------------------------------------------------------

inline mat XM_CALLCONV matLookToLH(fvec EyePosition, fvec EyeDirection, fvec UpDirection) noexcept
{
    return DirectX::XMMatrixLookToLH(EyePosition, EyeDirection, UpDirection);
}

//------------------------------------------------------------------------------

inline mat XM_CALLCONV matLookToRH(fvec EyePosition, fvec EyeDirection, fvec UpDirection) noexcept
{
    return DirectX::XMMatrixLookToRH(EyePosition, EyeDirection, UpDirection);
}

//------------------------------------------------------------------------------

inline mat XM_CALLCONV matPerspectiveLH(float ViewWidth, float ViewHeight, float NearZ, float FarZ) noexcept
{
    return DirectX::XMMatrixPerspectiveLH(ViewWidth, ViewHeight, NearZ, FarZ);
}

//------------------------------------------------------------------------------

inline mat XM_CALLCONV matPerspectiveRH(float ViewWidth, float ViewHeight, float NearZ, float FarZ) noexcept
{
    return DirectX::XMMatrixPerspectiveRH(ViewWidth, ViewHeight, NearZ, FarZ);
}

//------------------------------------------------------------------------------

inline mat XM_CALLCONV matPerspectiveFovLH(float FovAngleY, float AspectRatio, float NearZ, float FarZ) noexcept
{
    return DirectX::XMMatrixPerspectiveFovLH(FovAngleY, AspectRatio, NearZ, FarZ);
}

//------------------------------------------------------------------------------

inline mat XM_CALLCONV matPerspectiveFovRH(float FovAngleY, float AspectRatio, float NearZ, float FarZ) noexcept
{
    return DirectX::XMMatrixPerspectiveFovRH(FovAngleY, AspectRatio, NearZ, FarZ);
}

//------------------------------------------------------------------------------

inline mat XM_CALLCONV matPerspectiveOffCenterLH(float ViewLeft, float ViewRight, float ViewBottom, float ViewTop, float NearZ, float FarZ) noexcept
{
    return DirectX::XMMatrixPerspectiveOffCenterLH(ViewLeft, ViewRight, ViewBottom, ViewTop, NearZ, FarZ);
}

//------------------------------------------------------------------------------

inline mat XM_CALLCONV matPerspectiveOffCenterRH(float ViewLeft, float ViewRight, float ViewBottom, float ViewTop, float NearZ, float FarZ) noexcept
{
    return DirectX::XMMatrixPerspectiveOffCenterRH(ViewLeft, ViewRight, ViewBottom, ViewTop, NearZ, FarZ);
}

//------------------------------------------------------------------------------

inline mat XM_CALLCONV matOrthographicLH(float ViewWidth, float ViewHeight, float NearZ, float FarZ) noexcept
{
    return DirectX::XMMatrixOrthographicLH(ViewWidth, ViewHeight, NearZ, FarZ);
}

//------------------------------------------------------------------------------

inline mat XM_CALLCONV matOrthographicRH(float ViewWidth, float ViewHeight, float NearZ, float FarZ) noexcept
{
    return DirectX::XMMatrixOrthographicRH(ViewWidth, ViewHeight, NearZ, FarZ);
}

//------------------------------------------------------------------------------

inline mat XM_CALLCONV matOrthographicOffCenterLH(float ViewLeft, float ViewRight, float ViewBottom, float ViewTop, float NearZ, float FarZ) noexcept
{
    return DirectX::XMMatrixOrthographicOffCenterLH(ViewLeft, ViewRight, ViewBottom, ViewTop, NearZ, FarZ);
}

//------------------------------------------------------------------------------

inline mat XM_CALLCONV matOrthographicOffCenterRH(float ViewLeft, float ViewRight, float ViewBottom, float ViewTop, float NearZ, float FarZ) noexcept
{
    return DirectX::XMMatrixOrthographicOffCenterRH(ViewLeft, ViewRight, ViewBottom, ViewTop, NearZ, FarZ);
}

//------------------------------------------------------------------------------
// Reversed-Z helpers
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
//NOLINTEND(readability-identifier-naming)
