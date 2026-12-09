// decl
#include "D3D12Device.h"

// std
#include <memory>

// deps
#include <suffer/rhi/RHI.h>

namespace suffer::rhi::d3d12 {

std::unique_ptr<D3D12Device> D3D12Device::Create()
{
    auto device = std::unique_ptr<D3D12Device>{ new D3D12Device{} };
    if (!device->Init())
    {
        return nullptr;
    }
    return device;
}

bool D3D12Device::Init()
{
    return true;
}

std::unique_ptr<IDevice> CreateDevice()
{
    return D3D12Device::Create();
}

}
