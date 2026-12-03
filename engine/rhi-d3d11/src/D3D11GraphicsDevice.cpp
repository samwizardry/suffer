//// declaration
//#include "D3D11GraphicsDevice.h"
//
//// current target
//#include "suffer/rhi/d3d11/D3D11GraphicsDevice.h"
//
//namespace suffer::rhi::d3d11 {
//
//std::unique_ptr<D3D11GraphicsDevice> D3D11GraphicsDevice::Create()
//{
//    auto device = std::unique_ptr<D3D11GraphicsDevice>{ new D3D11GraphicsDevice{} };
//    if (!device->Init())
//    {
//        return nullptr;
//    }
//
//    return device;
//}
//
//bool D3D11GraphicsDevice::Init()
//{
//    return true;
//}
//
//D3D11GraphicsDevice::D3D11GraphicsDevice()
//{
//}
//
//D3D11GraphicsDevice::~D3D11GraphicsDevice()
//{
//}
//
//std::unique_ptr<IGraphicsDevice> CreateD3D11GraphicsDevice()
//{
//    return D3D11GraphicsDevice::Create();
//}
//
//}
