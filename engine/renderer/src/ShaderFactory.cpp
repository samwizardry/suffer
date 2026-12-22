// decl
#include "suffer/renderer/ShaderFactory.h"

// std
#include <filesystem>
#include <utility>
#include <string>
#include <string_view>

// deps
#include <suffer/core/Core.h>
#include <suffer/core/Log.h>
#include <suffer/rhi/RHI.h>

// target
#include "Constants.h"

namespace suffer::renderer {

ShaderFactory::ShaderFactory(nvrhi::IDevice& device, rhi::IShaderCompiler& shaderCompiler, std::filesystem::path basePath, bool debug)
    : m_device{ &device }
    , m_shaderCompiler{ &shaderCompiler }
    , m_basePath{ std::move(basePath) }
    , m_debug{ debug }
{
}

core::Scope<ShaderFactory> ShaderFactory::create(nvrhi::IDevice& device, rhi::IShaderCompiler& shaderCompiler, std::filesystem::path basePath, bool debug)
{
    return core::Scope<ShaderFactory>{ new ShaderFactory{ device, shaderCompiler, std::move(basePath), debug } };
}

nvrhi::ShaderHandle ShaderFactory::getOrLoad(std::string_view name, std::string_view entryPoint, nvrhi::ShaderType shaderType)
{
    const detail::ShaderDefinition shaderDefinition{
        .name = std::string{ name },
        .entryPoint = std::string{ entryPoint },
        .shaderType = shaderType
    };

    auto found = m_shaders.find(shaderDefinition);
    if (found != m_shaders.end())
    {
        SUFFER_LOG_DEBUG(ShaderFactoryLogCategory, "Shader '{}' found.", name);
        return found->second;
    }

    SUFFER_LOG_DEBUG(ShaderFactoryLogCategory, "Trying to load shader '{}'.", name);

    rhi::CompiledShader compiled;

    std::filesystem::path path{ m_basePath };
    path.append(name);

    std::string target;
    switch (shaderType)
    {
    case nvrhi::ShaderType::Vertex: target = "vs_6_2"; break;
    case nvrhi::ShaderType::Pixel: target = "ps_6_2"; break;
    default:
        SUFFER_LOG_ERROR(ShaderFactoryLogCategory, "ShaderType not supported.");
        return nullptr;
    }

    if (!m_shaderCompiler->compileShader(path, entryPoint, target, m_debug, compiled))
    {
        SUFFER_LOG_ERROR(ShaderFactoryLogCategory, "Shader '{}' compilation failed.", name);
        return nullptr;
    }

    nvrhi::ShaderHandle shader = m_device->createShader(nvrhi::ShaderDesc{}
        .setShaderType(shaderType)
        .setDebugName(std::string{ name }),
        compiled.bytecode.data(),
        compiled.bytecode.size());

    if (!shader)
    {
        SUFFER_LOG_ERROR(ShaderFactoryLogCategory, "Shader '{}' creation failed.", name);
        return nullptr;
    }

    m_shaders[shaderDefinition] = shader;
    return shader;
}

}
