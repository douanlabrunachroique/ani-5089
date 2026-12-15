#include "NKRenderer/NkRenderer.h"
#include "NKRenderer/Tools/Render3D/NkRender3D.h"
#include "NKRenderer/Mesh/NkMeshSystem.h"
#include "NKRHI/Core/NkDeviceFactory.h"

using namespace nkentseu;
using namespace nkentseu::renderer;

int main() {
    // Sous-systeme nomme : NK_SS_RENDER3D uniquement
    NkRendererConfig cfg{};
    cfg.subsystems = NK_SS_RENDER3D;

    // Camera : position (0, 1.70, 1.5), target (0, 1.40, -2), up (0, 1, 0), fovY 70, near 0.05, far 200
    NkCamera3DData cam{};
    cam.position  = { 0.f, 1.70f, 1.5f };
    cam.target    = { 0.f, 1.40f, -2.f };
    cam.up        = { 0.f, 1.f, 0.f };
    cam.fovY      = 70.f;
    cam.nearPlane = 0.05f;
    cam.farPlane  = 200.f;

    // Lumiere directionnelle (soleil)
    NkLightDesc sun{};
    sun.type      = NkLightType::NK_DIRECTIONAL;
    sun.direction = { -0.4f, -1.f, -0.3f };
    sun.color     = { 1.f, 0.95f, 0.85f };
    sun.intensity = 3.f;

    // Cube unitaire pris du systeme de maillages, place 2 m devant la camera (z = -0.5)
    NkDrawCall3D dc{};
    // dc.mesh = meshes->GetCube();
    dc.transform = NkMat4f::Translate({ 0.f, 1.5f, -0.5f });
    dc.aabb      = { { -0.5f, 1.0f, -1.0f }, { 0.5f, 2.0f, 0.0f } };
    dc.tint      = { 1.f, 1.f, 1.f };
    // r3d->Submit(dc);
    return 0;
}
