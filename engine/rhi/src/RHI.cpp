module;

#include <nvrhi/nvrhi.h>
#include <suffer/core/LogMacros.h>

module suffer.rhi;

import suffer.core.log;

import suffer.rhi.constants;

namespace suffer::rhi {

DefaultMessageCallback& DefaultMessageCallback::getInstance()
{
    static DefaultMessageCallback s_instance;
    return s_instance;
}

void DefaultMessageCallback::message(nvrhi::MessageSeverity severity, const char* messageText)
{
    if (messageText == nullptr)
    {
        return;
    }

    switch (severity)
    {
    case nvrhi::MessageSeverity::Info:
        SUFFER_LOG_INFO(RHILogCategory, messageText);
        break;
    case nvrhi::MessageSeverity::Warning:
        SUFFER_LOG_WARN(RHILogCategory, messageText);
        break;
    case nvrhi::MessageSeverity::Error:
        SUFFER_LOG_ERROR(RHILogCategory, messageText);
        break;
    case nvrhi::MessageSeverity::Fatal:
        SUFFER_LOG_FATAL(RHILogCategory, messageText);
        break;
    }
}

}
