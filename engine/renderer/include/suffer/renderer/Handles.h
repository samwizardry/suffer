#pragma once

// deps
#include <suffer/core/containers/SlotMap.h>

namespace suffer::renderer {

struct TextureTag {};
struct SamplerTag {};
struct MeshTag {};
struct MaterialTemplateTag {};
struct MaterialTag {};

using TextureHandle = core::SlotHandle<TextureTag>;
using SamplerHandle = core::SlotHandle<SamplerTag>;
using MeshHandle = core::SlotHandle<MeshTag>;
using MaterialTemplateHandle = core::SlotHandle<MaterialTemplateTag>;
using MaterialHandle = core::SlotHandle<MaterialTag>;

}
