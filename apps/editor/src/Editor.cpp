//#include <suffer/client/ClientHost.h>
//#include <suffer/core/Log.h>
//#include <suffer/platform/IWindow.h>
//#include <suffer/rhi/IGraphicsDevice.h>
//
//#if defined(SUFFER_SUPPORTS_RHI_D3D11)
//#include <suffer/rhi/d3d11/D3D11GraphicsDevice.h>
//#elif defined(SUFFER_SUPPORTS_RHI_OPENGL)
//#include <suffer/rhi/opengl/OpenGLDevice.h>
//#endif
//
//#include <memory>

//namespace {
//
//std::unique_ptr<suffer::rhi::IGraphicsDevice> CreateGraphicsDevice()
//{
//#if defined(SUFFER_SUPPORTS_RHI_D3D11)
//    return suffer::rhi::d3d11::CreateD3D11GraphicsDevice();
//#elif defined(SUFFER_SUPPORTS_RHI_OPENGL)
//    return suffer::rhi::opengl::CreateOpenGLDevice();
//#else
//    return nullptr;
//#endif
//}
//
//}

int main()
{
    //suffer::core::Log::Info("Starting suffer editor (Windows only)...");

    //suffer::platform::WindowDesc windowDesc{};
    //windowDesc.Title = "Suffer Editor";
    //windowDesc.Width = 1280;
    //windowDesc.Height = 960;

    //auto window = suffer::platform::CreateWindow(windowDesc);
    //auto graphicsDevice = CreateGraphicsDevice();
    //if (!window || !graphicsDevice) {
    //    suffer::core::Log::Info("Failed to initialize editor subsystems");
    //    return 1;
    //}

    //suffer::client::ClientHost host(*window, *graphicsDevice);
    //host.Run();
    return 0;
}
