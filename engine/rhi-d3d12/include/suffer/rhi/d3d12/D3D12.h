#pragma once

// std
#include <string>
#include <vector>

// deps
#include <suffer/core/Core.h>
#include <suffer/core/EventBus.h>
#include <suffer/platform/IWindow.h>
#include <suffer/rhi/RHI.h>

#ifndef SUFFER_D3D12_SDK_VERSION
#error "SUFFER_D3D12_SDK_VERSION must be defined by suffer-rhi-d3d12 CMake target"
#endif

// NOLINTBEGIN(cppcoreguidelines-macro-usage)
#define SUFFER_D3D12_AGILITY_EXPORTS                                                                 \
    extern "C" {                                                                                     \
        __declspec(dllexport) extern const std::uint32_t D3D12SDKVersion = SUFFER_D3D12_SDK_VERSION; \
        __declspec(dllexport) extern const char* const D3D12SDKPath = ".\\D3D12\\";                  \
    }                                                                                                \
    static_assert(true)
// NOLINTEND(cppcoreguidelines-macro-usage)

namespace suffer::rhi::d3d12 {

[[nodiscard]] core::Scope<RenderDevice> createRenderDevice(const RenderDeviceDesc& desc,
    platform::IWindow& window,
    core::EventBus& eventBus);

[[nodiscard]] bool compileShader(
    const std::wstring& path,
    const std::wstring& entryPoint,
    const std::wstring& targetProfile,
    bool isDebug,
    CompiledShader& out);

[[nodiscard]] bool compileShader(
    const std::wstring& path,
    const std::vector<std::wstring>& args,
    CompiledShader& out);
}
