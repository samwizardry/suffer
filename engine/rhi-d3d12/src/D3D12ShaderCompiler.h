#pragma once

// std
#include <filesystem>
#include <string>
#include <string_view>
#include <vector>

// deps
#include <windows.h>
#include <wrl/client.h>
#include <directx-dxc/dxcapi.h>
#include <suffer/core/Core.h>
#include <suffer/rhi/RHI.h>

namespace suffer::rhi::d3d12 {

class D3D12ShaderCompiler final : public IShaderCompiler
{
private:
    Microsoft::WRL::ComPtr<IDxcUtils> m_utils = nullptr;
    Microsoft::WRL::ComPtr<IDxcCompiler3> m_compiler = nullptr;
    Microsoft::WRL::ComPtr<IDxcIncludeHandler> m_defaultIncludeHandler = nullptr;

public:
    [[nodiscard]] static core::Scope<D3D12ShaderCompiler> create();

    ~D3D12ShaderCompiler() override = default;

    D3D12ShaderCompiler(const D3D12ShaderCompiler&) = delete;
    D3D12ShaderCompiler& operator=(const D3D12ShaderCompiler&) = delete;
    D3D12ShaderCompiler(D3D12ShaderCompiler&&) = delete;
    D3D12ShaderCompiler& operator=(D3D12ShaderCompiler&&) = delete;

    [[nodiscard]] bool compileShader(
        const std::filesystem::path& path,
        std::string_view entryPoint,
        std::string_view targetProfile,
        bool isDebug,
        CompiledShader& out) override;

    [[nodiscard]] bool compileShader(
        const std::filesystem::path& path,
        const std::vector<std::string>& args,
        CompiledShader& out) override;

private:
    D3D12ShaderCompiler() = default;
    [[nodiscard]] bool init();
};

}
