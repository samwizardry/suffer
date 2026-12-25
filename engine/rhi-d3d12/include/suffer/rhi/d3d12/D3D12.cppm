export module suffer.rhi.d3d12;

export import suffer.core;
export import suffer.core.eventbus;
export import suffer.platform.window;
export import suffer.rhi;

export namespace suffer::rhi::d3d12 {

[[nodiscard]] core::Scope<RenderDevice> createRenderDevice(const RenderDeviceDesc& desc,
    platform::IWindow& window,
    core::EventBus& eventBus);

[[nodiscard]] core::Scope<IShaderCompiler> createShaderCompiler();

}
