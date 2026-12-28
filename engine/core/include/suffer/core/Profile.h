#pragma once

// deps
#include <suffer/core/Core.h>

#if defined(SUFFER_ENABLE_TRACY) && SUFFER_ENABLE_TRACY && SUFFER_ENABLE_DEV_TOOLS

#ifndef TRACY_ENABLE
#define TRACY_ENABLE
#endif

#include <tracy/Tracy.hpp>

#define SUFFER_PROFILE_FRAME()             FrameMark
#define SUFFER_PROFILE_FRAME_N(name)       FrameMarkNamed(name)
#define SUFFER_PROFILE_ZONE()              ZoneScoped
#define SUFFER_PROFILE_ZONE_N(name)        ZoneScopedN(name)
#define SUFFER_PROFILE_ZONE_C(name, color) ZoneScopedNC(name, color)
#define SUFFER_PROFILE_THREAD(name)        tracy::SetThreadName(name)
#define SUFFER_PROFILE_PLOT(name, value)   TracyPlot(name, value)
#define SUFFER_PROFILE_LOCK(type, var)     TracyLockable(type, var)
#define SUFFER_PROFILE_ALLOC(ptr, size)    TracyAlloc(ptr, size)
#define SUFFER_PROFILE_FREE(ptr)           TracyFree(ptr)

#else

#define SUFFER_PROFILE_FRAME()             ((void)0)
#define SUFFER_PROFILE_FRAME_N(name)       ((void)(name))
#define SUFFER_PROFILE_ZONE()              ((void)0)
#define SUFFER_PROFILE_ZONE_N(name)        ((void)(name))
#define SUFFER_PROFILE_ZONE_C(name, color) ((void)(name), (void)(color))
#define SUFFER_PROFILE_THREAD(name)        ((void)(name))
#define SUFFER_PROFILE_PLOT(name, value)   ((void)(name), (void)(value))
#define SUFFER_PROFILE_LOCK(type, var)     type var
#define SUFFER_PROFILE_ALLOC(ptr, size)    ((void)(ptr), (void)(size))
#define SUFFER_PROFILE_FREE(ptr)           ((void)(ptr))

#endif
