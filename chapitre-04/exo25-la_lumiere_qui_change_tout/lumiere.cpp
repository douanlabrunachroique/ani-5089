#include "NKRenderer/NkRenderer.h"
#include "NKRenderer/Tools/Render3D/NkRender3D.h"

using namespace nkentseu;
using namespace nkentseu::renderer;

void ConfigureLumiere(NkRendererConfig& cfg, NkLightDesc& sun) {
    cfg.subsystems = NK_SS_RENDER3D | NK_SS_SHADOW;

    sun.type       = NkLightType::NK_DIRECTIONAL;
    sun.direction  = { -0.4f, -1.0f, -0.3f };
    sun.color      = { 1.0f, 0.95f, 0.85f };
    sun.intensity  = 3.0f;
    sun.castShadow = true;
}
