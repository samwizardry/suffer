#pragma once

// deps
#include <suffer/rhi/RHI.h>

namespace suffer::rhi::d3d12 {

class D3D12Device final : public IDevice
{
public:
    [[nodiscard]] static std::unique_ptr<D3D12Device> Create();

    ~D3D12Device() override = default;

    D3D12Device(const D3D12Device&) = delete;
    D3D12Device& operator=(const D3D12Device&) = delete;
    D3D12Device(D3D12Device&&) = delete;
    D3D12Device& operator=(D3D12Device&&) = delete;

private:
    D3D12Device() = default;
    [[nodiscard]] bool Init();
};

}
