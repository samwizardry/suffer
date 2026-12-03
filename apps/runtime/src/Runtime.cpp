//// std
//#include <memory>
//
//// third party
//#include <suffer/client/ClientHost.h>
//#include <suffer/core/Log.h>
//#include <suffer/platform/IWindow.h>
//#include <suffer/platform/IPlatform.h>
//#include <suffer/rhi/IGraphicsDevice.h>
//
//#if defined(SUFFER_SUPPORTS_RHI_D3D11)
//#include <suffer/rhi/d3d11/D3D11GraphicsDevice.h>
//#elif defined(SUFFER_SUPPORTS_RHI_OPENGL)
//#include <suffer/rhi/opengl/GLGraphicsDevice.h>
//#endif
//
//namespace {
//
//std::unique_ptr<suffer::rhi::IGraphicsDevice> CreateGraphicsDevice(const suffer::platform::IWindow& window)
//{
//#if defined(SUFFER_SUPPORTS_RHI_D3D11)
//    return suffer::rhi::d3d11::CreateD3D11GraphicsDevice();
//#elif defined(SUFFER_SUPPORTS_RHI_OPENGL)
//    return suffer::rhi::opengl::CreateGLGraphicsDevice(window);
//#else
//    return nullptr;
//#endif
//}
//
//}

int main()
{
    //suffer::core::Log::Info("Starting suffer runtime...");

    //auto platform = suffer::platform::CreatePlatform();

    //if (!platform)
    //{
    //    suffer::core::Log::Info("Failed to initialize platform.");
    //    return 1;
    //}

    //suffer::platform::WindowDesc windowDesc{};
    //windowDesc.Title = "Suffer Runtime";
    //windowDesc.WindowHints = suffer::platform::WindowHints::Resizable;
    //windowDesc.GraphicsAPIHint = suffer::platform::GraphicsAPIHint::OpenGL;

    //auto window = platform->CreateWindow(windowDesc);
    //if (!window) {
    //    suffer::core::Log::Info("Failed to initialize window.");
    //    return 1;
    //}

    //auto graphicsDevice = CreateGraphicsDevice(*window);
    //if (!graphicsDevice) {
    //    suffer::core::Log::Info("Failed to initialize graphics device.");
    //    return 1;
    //}

    //graphicsDevice->SetClearColor({ 0.2f, 0.3f, 0.3f, 1.0f });

    //suffer::client::ClientHost host(*platform, *window, *graphicsDevice);
    //host.Run();
    return 0;
}
