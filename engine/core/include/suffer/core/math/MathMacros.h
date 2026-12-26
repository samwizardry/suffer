#pragma once

// NOLINTBEGIN(cppcoreguidelines-macro-usage)
#if defined(_MSC_VER) && !defined(_M_ARM) && !defined(_M_ARM64) && !defined(_M_HYBRID_X86_ARM64) && !defined(_M_ARM64EC) && !defined(_MANAGED) && !defined(_M_CEE) && (!defined(_M_IX86_FP) || (_M_IX86_FP > 1))
#define SUFFER_MATH_CALLCONV __vectorcall
#elif defined(__GNUC__) || defined(__clang__)
#define SUFFER_MATH_CALLCONV
#else
#define SUFFER_MATH_CALLCONV __fastcall
#endif
// NOLINTEND(cppcoreguidelines-macro-usage)
