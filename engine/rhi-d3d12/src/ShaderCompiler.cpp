// std
#include <vector>
#include <cstdint>
#include <cstring>
#include <string>
#include <cstddef>

// deps
#include <suffer/core/Log.h>
#include <suffer/rhi/RHI.h>
// windows / com
#include <windows.h>
#include <wrl/client.h>
// directx 12
#include <directx-dxc/dxcapi.h>
#include <directx-dxc/d3d12shader.h>

// target
#include "suffer/rhi/d3d12/D3D12.h"
#include "Constants.h"
#include "Utils.h"

namespace suffer::rhi::d3d12 {


[[nodiscard]] bool compileShader(
    const std::wstring& path,
    const std::wstring& entryPoint,
    const std::wstring& targetProfile,
    bool isDebug,
    CompiledShader& out)
{
    std::vector<std::wstring> args;
    args.emplace_back(path); // имя файла (для сообщений об ошибках и PDB)

    if (!entryPoint.empty())
    {
        args.emplace_back(L"-E");
        args.emplace_back(entryPoint);
    }

    args.emplace_back(L"-T");
    args.emplace_back(targetProfile);

    args.emplace_back(L"-HV");
    args.emplace_back(L"2021");

    args.emplace_back(DXC_ARG_PACK_MATRIX_ROW_MAJOR);
    args.emplace_back(DXC_ARG_ENABLE_STRICTNESS);
    args.emplace_back(DXC_ARG_WARNINGS_ARE_ERRORS);
    //args.emplace_back(L"-enable-16bit-types");

    if (isDebug)
    {
        args.emplace_back(DXC_ARG_DEBUG);
        args.emplace_back(DXC_ARG_SKIP_OPTIMIZATIONS);
        args.emplace_back(L"-Qembed_debug");
    }
    else
    {
        args.emplace_back(DXC_ARG_OPTIMIZATION_LEVEL3);
        args.emplace_back(DXC_ARG_DEBUG);
        args.emplace_back(DXC_ARG_DEBUG_NAME_FOR_BINARY);
        args.emplace_back(L"-Qstrip_debug");
        args.emplace_back(L"-Qstrip_reflect");
    }

    return compileShader(path, args, out);
}

//NOLINTBEGIN(readability-function-cognitive-complexity)
[[nodiscard]] bool compileShader(
    const std::wstring& path,
    const std::vector<std::wstring>& args,
    CompiledShader& out)
{
    out = {};

    // Initialization
    Microsoft::WRL::ComPtr<IDxcUtils> utils = nullptr;
    Microsoft::WRL::ComPtr<IDxcCompiler3> compiler = nullptr;
    Microsoft::WRL::ComPtr<IDxcIncludeHandler> defaultIncludeHandler = nullptr;

    HRESULT hr = DxcCreateInstance(CLSID_DxcUtils, IID_PPV_ARGS(&utils));
    if (FAILED(hr))
    {
        SUFFER_LOG_ERROR(D3D12LogCategory, "Cannot create IDxcUtils. DxcCreateInstance failed with error code: {:#010x}",
            static_cast<uint32_t>(hr));
        return false;
    }

    hr = DxcCreateInstance(CLSID_DxcCompiler, IID_PPV_ARGS(&compiler));
    if (FAILED(hr))
    {
        SUFFER_LOG_ERROR(D3D12LogCategory, "Cannot create IDxcCompiler3. DxcCreateInstance failed with error code: {:#010x}",
            static_cast<uint32_t>(hr));
        return false;
    }

    hr = utils->CreateDefaultIncludeHandler(&defaultIncludeHandler);
    if (FAILED(hr))
    {
        SUFFER_LOG_ERROR(D3D12LogCategory, "Cannot create IDxcIncludeHandler. CreateDefaultIncludeHandler failed with error code: {:#010x}",
            static_cast<uint32_t>(hr));
        return false;
    }

    // Use IDxcUtils to load the text file
    uint32_t codePage = CP_UTF8;
    Microsoft::WRL::ComPtr<IDxcBlobEncoding> sourceBlob = nullptr;

    hr = utils->LoadFile(path.c_str(), &codePage, &sourceBlob);
    if (FAILED(hr))
    {
        SUFFER_LOG_ERROR(D3D12LogCategory, "LoadFile failed with error code: {:#010x}",
            static_cast<uint32_t>(hr));
        return false;
    }

    // Create a DxcBuffer buffer to the source code
    BOOL knownEncoding = FALSE;
    UINT32 encoding = DXC_CP_UTF8;
    hr = sourceBlob->GetEncoding(&knownEncoding, &encoding);
    if (FAILED(hr))
    {
        SUFFER_LOG_ERROR(D3D12LogCategory, "GetEncoding failed with error code: {:#010x}",
            static_cast<uint32_t>(hr));
        return false;
    }

    DxcBuffer sourceBuffer{};
    sourceBuffer.Ptr = sourceBlob->GetBufferPointer();
    sourceBuffer.Size = sourceBlob->GetBufferSize();
    sourceBuffer.Encoding = knownEncoding ? encoding : DXC_CP_UTF8;

    // Compile
    std::vector<LPCWSTR> rawArgs;
    rawArgs.reserve(args.size());
    for (const auto& arg : args)
    {
        rawArgs.push_back(arg.c_str());
    }

    Microsoft::WRL::ComPtr<IDxcResult> result = nullptr;
    hr = compiler->Compile(
        &sourceBuffer,
        rawArgs.data(),
        static_cast<UINT32>(rawArgs.size()),
        defaultIncludeHandler.Get(),
        IID_PPV_ARGS(result.GetAddressOf()));

    if (FAILED(hr) || !result)
    {
        SUFFER_LOG_ERROR(D3D12LogCategory, "Compile failed with error code: {:#010x}",
            static_cast<uint32_t>(hr));
        return false;
    }

    // Read errors and warning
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
            static_cast<uint32_t>(hr),
            static_cast<uint32_t>(compileStatus));
        return false;
    }

    // Get the DX intermediate language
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
            static_cast<uint32_t>(hr));
        return false;
    }

    // Get PDB and generated name (<hash>.pdb) for PIX.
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
                static_cast<uint32_t>(hr));
        }
    }

    // Get shader hash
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
                static_cast<uint32_t>(hr));
        }
    }

    return true;
}
//NOLINTEND(readability-function-cognitive-complexity)

}
