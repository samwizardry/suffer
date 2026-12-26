#include <suffer/rhi/d3d12/D3D12.h>

#include <cstddef>
#include <cstdint>
#include <cstring>
#include <filesystem>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

#include <windows.h>
#include <wrl/client.h>
#include <directx-dxc/dxcapi.h>

#include <suffer/core/Core.h>
#include <suffer/core/Log.h>
#include <suffer/rhi/RHI.h>

#include "Constants.h"
#include "Utils.h"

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

core::Scope<IShaderCompiler> createShaderCompiler()
{
    return D3D12ShaderCompiler::create();
}

core::Scope<D3D12ShaderCompiler> D3D12ShaderCompiler::create()
{
    core::Scope<D3D12ShaderCompiler> compiler{ new D3D12ShaderCompiler{} };
    if (!compiler->init())
    {
        return nullptr;
    }
    return compiler;
}

bool D3D12ShaderCompiler::init()
{
    HRESULT hr = DxcCreateInstance(CLSID_DxcUtils, IID_PPV_ARGS(&m_utils));
    if (FAILED(hr))
    {
        SUFFER_LOG_ERROR(D3D12LogCategory, "Cannot create IDxcUtils. DxcCreateInstance failed with error code: {:#010x}",
            static_cast<std::uint32_t>(hr));
        return false;
    }

    hr = DxcCreateInstance(CLSID_DxcCompiler, IID_PPV_ARGS(&m_compiler));
    if (FAILED(hr))
    {
        SUFFER_LOG_ERROR(D3D12LogCategory, "Cannot create IDxcCompiler3. DxcCreateInstance failed with error code: {:#010x}",
            static_cast<std::uint32_t>(hr));
        return false;
    }

    hr = m_utils->CreateDefaultIncludeHandler(&m_defaultIncludeHandler);
    if (FAILED(hr))
    {
        SUFFER_LOG_ERROR(D3D12LogCategory, "Cannot create IDxcIncludeHandler. CreateDefaultIncludeHandler failed with error code: {:#010x}",
            static_cast<std::uint32_t>(hr));
        return false;
    }

    return true;
}

bool D3D12ShaderCompiler::compileShader(
    const std::filesystem::path& path,
    std::string_view entryPoint,
    std::string_view targetProfile,
    bool isDebug,
    CompiledShader& out)
{
    std::vector<std::string> args;

    if (!entryPoint.empty())
    {
        args.emplace_back("-E");
        args.emplace_back(entryPoint);
    }

    args.emplace_back("-T");
    args.emplace_back(targetProfile);

    args.emplace_back("-HV");
    args.emplace_back("2021");

    args.emplace_back("-Zpr"); // DXC_ARG_PACK_MATRIX_ROW_MAJOR
    args.emplace_back("-Ges"); // DXC_ARG_ENABLE_STRICTNESS
    args.emplace_back("-WX"); // DXC_ARG_WARNINGS_ARE_ERRORS
    //args.emplace_back("-enable-16bit-types");

    if (isDebug)
    {
        args.emplace_back("-Zi"); // DXC_ARG_DEBUG
        args.emplace_back("-Od"); // DXC_ARG_SKIP_OPTIMIZATIONS
        args.emplace_back("-Qembed_debug");
    }
    else
    {
        args.emplace_back("-O3"); // DXC_ARG_OPTIMIZATION_LEVEL3
        args.emplace_back("-Zi"); // DXC_ARG_DEBUG
        args.emplace_back("-Zsb"); // DXC_ARG_DEBUG_NAME_FOR_BINARY
        args.emplace_back("-Qstrip_debug");
        args.emplace_back("-Qstrip_reflect");
    }

    return compileShader(path, args, out);
}

//NOLINTBEGIN(readability-function-cognitive-complexity)
bool D3D12ShaderCompiler::compileShader(
    const std::filesystem::path& path,
    const std::vector<std::string>& args,
    CompiledShader& out)
{
    out = {};
    HRESULT hr = E_FAIL;

    // Получение текста исходника
    std::uint32_t codePage = CP_UTF8;
    Microsoft::WRL::ComPtr<IDxcBlobEncoding> sourceBlob = nullptr;

    hr = m_utils->LoadFile(path.c_str(), &codePage, &sourceBlob);
    if (FAILED(hr))
    {
        SUFFER_LOG_ERROR(D3D12LogCategory, "LoadFile failed with error code: {:#010x}",
            static_cast<std::uint32_t>(hr));
        return false;
    }

    // Создание DxcBuffer исходника
    BOOL knownEncoding = FALSE;
    UINT32 encoding = DXC_CP_UTF8;
    hr = sourceBlob->GetEncoding(&knownEncoding, &encoding);
    if (FAILED(hr))
    {
        SUFFER_LOG_ERROR(D3D12LogCategory, "GetEncoding failed with error code: {:#010x}",
            static_cast<std::uint32_t>(hr));
        return false;
    }

    DxcBuffer sourceBuffer{};
    sourceBuffer.Ptr = sourceBlob->GetBufferPointer();
    sourceBuffer.Size = sourceBlob->GetBufferSize();
    sourceBuffer.Encoding = knownEncoding ? encoding : DXC_CP_UTF8;

    // Перевод аргументов в LPCWSTR формат
    std::vector<std::wstring> wargs;
    wargs.reserve(args.size() + 1);

    wargs.emplace_back(path.c_str()); // имя файла (для сообщений об ошибках и PDB)

    for (const auto& arg : args)
    {
        std::wstring warg;
        if (!utf8ToWString(arg, warg))
        {
            SUFFER_LOG_ERROR(D3D12LogCategory, "utf8ToWString failed.");
            return false;
        }
        wargs.push_back(std::move(warg));
    }

    std::vector<LPCWSTR> rawArgs;
    rawArgs.reserve(wargs.size());
    for (const auto& warg : wargs)
    {
        rawArgs.push_back(warg.c_str());
    }

    // Компиляция
    Microsoft::WRL::ComPtr<IDxcResult> result = nullptr;
    hr = m_compiler->Compile(
        &sourceBuffer,
        rawArgs.data(),
        static_cast<UINT32>(rawArgs.size()),
        m_defaultIncludeHandler.Get(),
        IID_PPV_ARGS(result.GetAddressOf()));

    if (FAILED(hr) || !result)
    {
        SUFFER_LOG_ERROR(D3D12LogCategory, "Compile failed with error code: {:#010x}",
            static_cast<std::uint32_t>(hr));
        return false;
    }

    // Проверка статуса компиляции, вывод ошибок и предупреждений
    HRESULT compileStatus = S_OK;
    hr = result->GetStatus(&compileStatus);
    const bool failed = FAILED(hr) || FAILED(compileStatus);

    Microsoft::WRL::ComPtr<IDxcBlobUtf8> errorMsgs = nullptr;
    (void)result->GetOutput(DXC_OUT_ERRORS, IID_PPV_ARGS(&errorMsgs), nullptr);
    if (errorMsgs && errorMsgs->GetStringLength() > 0)
    {
        if (failed)
        {
            SUFFER_LOG_ERROR(D3D12LogCategory, errorMsgs->GetStringPointer());
        }
        else
        {
            SUFFER_LOG_WARN(D3D12LogCategory, errorMsgs->GetStringPointer());
        }
    }

    if (failed)
    {
        SUFFER_LOG_ERROR(D3D12LogCategory, "Shader compilation failed. GetStatus={:#010x}, status={:#010x}",
            static_cast<std::uint32_t>(hr),
            static_cast<std::uint32_t>(compileStatus));
        return false;
    }

    // Получение байт кода
    Microsoft::WRL::ComPtr<IDxcBlob> dxil = nullptr;
    hr = result->GetOutput(DXC_OUT_OBJECT, IID_PPV_ARGS(&dxil), nullptr);

    if (SUCCEEDED(hr) && dxil && dxil->GetBufferSize() > 0)
    {
        out.bytecode.resize(dxil->GetBufferSize());
        std::memcpy(out.bytecode.data(), dxil->GetBufferPointer(), out.bytecode.size());
    }
    else
    {
        SUFFER_LOG_ERROR(D3D12LogCategory, "GetOutput for DXC_OUT_OBJECT failed with error code: {:#010x}",
            static_cast<std::uint32_t>(hr));
        return false;
    }

    // Получение PDB и имени (<hash>.pdb) для PIX
    if (result->HasOutput(DXC_OUT_PDB))
    {
        Microsoft::WRL::ComPtr<IDxcBlob> pdb;
        Microsoft::WRL::ComPtr<IDxcBlobWide> pdbName;
        hr = result->GetOutput(DXC_OUT_PDB, IID_PPV_ARGS(&pdb), &pdbName);

        if (SUCCEEDED(hr) && pdb && pdb->GetBufferSize() > 0)
        {
            out.pdb.resize(pdb->GetBufferSize());
            std::memcpy(out.pdb.data(), pdb->GetBufferPointer(), out.pdb.size());
            if (pdbName)
            {
                if (!wstringToUtf8(pdbName->GetStringPointer(), out.pdbName))
                {
                    SUFFER_LOG_WARN(D3D12LogCategory, "Failed to convert pdbName wstring to UTF-8.");
                }
            }
        }
        else
        {
            SUFFER_LOG_WARN(D3D12LogCategory, "GetOutput for DXC_OUT_PDB failed with error code: {:#010x}",
                static_cast<std::uint32_t>(hr));
        }
    }

    // Получение хеша шейдера
    static_assert(sizeof(DxcShaderHash) == sizeof(rhi::ShaderHash));
    static_assert(offsetof(DxcShaderHash, HashDigest) == offsetof(rhi::ShaderHash, hashDigest));

    if (result->HasOutput(DXC_OUT_SHADER_HASH))
    {
        Microsoft::WRL::ComPtr<IDxcBlob> hashBlob;
        hr = result->GetOutput(DXC_OUT_SHADER_HASH, IID_PPV_ARGS(&hashBlob), nullptr);

        if (SUCCEEDED(hr) && hashBlob && hashBlob->GetBufferSize() == sizeof(DxcShaderHash))
        {
            std::memcpy(&out.hash, hashBlob->GetBufferPointer(), sizeof(DxcShaderHash));
        }
        else
        {
            SUFFER_LOG_WARN(D3D12LogCategory, "GetOutput for DXC_OUT_SHADER_HASH failed with error code: {:#010x}",
                static_cast<std::uint32_t>(hr));
        }
    }

    return true;
}
//NOLINTEND(readability-function-cognitive-complexity)

}
