module;

#include <windows.h>
#include <suffer/core/LogMacros.h>

export module suffer.rhi.d3d12.utils;

import std;

export import suffer.core.log;

export import suffer.rhi.d3d12.constants;

export namespace suffer::rhi::d3d12 {

[[nodiscard]] inline bool wstringToUtf8(std::wstring_view src, std::string& dest)
{
    if (src.empty())
    {
        dest.clear();
        return true;
    }

    // https://docs.microsoft.com/en-us/windows/win32/api/stringapiset/nf-stringapiset-widechartomultibyte
    // Returns the size in bytes, this differs from MultiByteToWideChar, which returns the size in characters
    const int sizeInBytes = WideCharToMultiByte(
        CP_UTF8,                        // CodePage
        WC_ERR_INVALID_CHARS,           // dwFlags
        src.data(),                     // lpWideCharStr
        static_cast<int>(src.size()),   // cchWideChar
        nullptr,                        // lpMultiByteStr
        0,                              // cbMultiByte
        nullptr,                        // lpDefaultChar
        nullptr                         // lpUsedDefaultChar
    );

    if (sizeInBytes <= 0)
    {
        SUFFER_LOG_ERROR(D3D12LogCategory, "WideCharToMultiByte [1] failed.");
        return false;
    }

    dest.resize(static_cast<std::size_t>(sizeInBytes));

    const int written =
        WideCharToMultiByte(
            CP_UTF8,                        // CodePage
            WC_ERR_INVALID_CHARS,           // dwFlags
            src.data(),                     // lpWideCharStr
            static_cast<int>(src.size()),   // cchWideChar
            dest.data(),                    // lpMultiByteStr
            sizeInBytes,                    // cbMultiByte
            nullptr,                        // lpDefaultChar
            nullptr                         // lpUsedDefaultChar
        );

    if (written <= 0)
    {
        dest.clear();
        SUFFER_LOG_ERROR(D3D12LogCategory, "WideCharToMultiByte [2] failed.");
        return false;
    }

    return true;
}

[[nodiscard]] inline bool utf8ToWString(std::string_view src, std::wstring& dest)
{
    if (src.empty())
    {
        dest.clear();
        return true;
    }

    // https://docs.microsoft.com/en-us/windows/win32/api/stringapiset/nf-stringapiset-multibytetowidechar
    // Returns the size in characters, this differs from WideCharToMultiByte, which returns the size in bytes
    auto sizeInChars = MultiByteToWideChar(
        CP_UTF8,                        // CodePage
        MB_ERR_INVALID_CHARS,           // dwFlags
        src.data(),                     // lpMultiByteStr
        static_cast<int>(src.size()),   // cbMultiByte
        nullptr,                        // lpWideCharStr
        0                               // cchWideChar
    );

    if (sizeInChars <= 0)
    {
        SUFFER_LOG_ERROR(D3D12LogCategory, "MultiByteToWideChar [1] failed.");
        return false;
    }

    dest.resize(static_cast<std::size_t>(sizeInChars));
    const int written = MultiByteToWideChar(
        CP_UTF8,                        // CodePage
        MB_ERR_INVALID_CHARS,           // dwFlags
        src.data(),                     // lpMultiByteStr
        static_cast<int>(src.size()),   // cbMultiByte
        dest.data(),                    // lpWideCharStr
        sizeInChars                     // cchWideChar
    );

    if (written <= 0)
    {
        dest.clear();
        SUFFER_LOG_ERROR(D3D12LogCategory, "MultiByteToWideChar [2] failed.");
        return false;
    }

    return true;
}

}
