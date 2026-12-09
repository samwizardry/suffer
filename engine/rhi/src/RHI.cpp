// decl
#include "suffer/rhi/RHI.h"

// deps
#include <suffer/core/Log.h>

// target
#include "Constants.h"

namespace suffer::rhi {

DefaultMessageCallback& DefaultMessageCallback::GetInstance()
{
    static DefaultMessageCallback instance;
    return instance;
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

IGraphicsContext::IGraphicsContext(const GraphicsContextDesc& desc)
    : m_Desc{ desc }
{
}

}
