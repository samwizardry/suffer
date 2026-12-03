//#pragma once
//
//// std
//#include <memory>
//
//// third party
//#include <suffer/rhi/IGraphicsDevice.h>
//
//namespace suffer::rhi::d3d11 {
//
//class D3D11GraphicsDevice final : public IGraphicsDevice
//{
//public:
//    [[nodiscard]] static std::unique_ptr<D3D11GraphicsDevice> Create();
//
//    ~D3D11GraphicsDevice() override;
//
//    D3D11GraphicsDevice(const D3D11GraphicsDevice&) = delete;
//    D3D11GraphicsDevice& operator=(const D3D11GraphicsDevice&) = delete;
//    D3D11GraphicsDevice(D3D11GraphicsDevice&&) = delete;
//    D3D11GraphicsDevice& operator=(D3D11GraphicsDevice&&) = delete;
//
//    void SetClearColor(const rhi::Color& color) override;
//    void SetVSync(bool enabled) override;
//
//    void BeginFrame() override;
//    void EndFrame() override;
//
//private:
//    D3D11GraphicsDevice();
//
//    [[nodiscard]] bool Init();
//
//private:
//
//};
//
//}
