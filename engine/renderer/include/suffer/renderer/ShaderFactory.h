#pragma once

#include <cstddef>
#include <filesystem>
#include <string>
#include <string_view>
#include <unordered_map>

#include <nvrhi/nvrhi.h>

#include <suffer/core/Core.h>
#include <suffer/rhi/RHI.h>

namespace suffer::renderer::detail {

struct ShaderDefinition
{
    std::string name;
    std::string entryPoint;
    nvrhi::ShaderType shaderType;

    bool operator==(const ShaderDefinition& other) const = default;
};

struct ShaderDefinitionHash
{
    std::size_t operator()(const ShaderDefinition& sd) const noexcept
    {
        return suffer::core::hashValues(sd.name, sd.entryPoint, sd.shaderType);
    }
};

} // namespace suffer::renderer::detail

namespace suffer::renderer {

class ShaderFactory
{
private:
    nvrhi::IDevice* m_device{ nullptr };
    rhi::IShaderCompiler* m_shaderCompiler{ nullptr };
    std::filesystem::path m_basePath;
    bool m_debug{ false };

    std::unordered_map<detail::ShaderDefinition, nvrhi::ShaderHandle, detail::ShaderDefinitionHash> m_shaders;

public:
    [[nodiscard]] static core::Scope<ShaderFactory> create(nvrhi::IDevice& device, rhi::IShaderCompiler& shaderCompiler, std::filesystem::path basePath, bool debug);

    ~ShaderFactory() = default;

    ShaderFactory(const ShaderFactory&) = delete;
    ShaderFactory& operator=(const ShaderFactory&) = delete;
    ShaderFactory(ShaderFactory&&) = delete;
    ShaderFactory& operator=(ShaderFactory&&) = delete;

    [[nodiscard]] nvrhi::ShaderHandle getOrLoad(std::string_view name, std::string_view entryPoint, nvrhi::ShaderType shaderType);

private:
    ShaderFactory(nvrhi::IDevice& device, rhi::IShaderCompiler& shaderCompiler, std::filesystem::path basePath, bool debug);
};

} // namespace suffer::renderer
