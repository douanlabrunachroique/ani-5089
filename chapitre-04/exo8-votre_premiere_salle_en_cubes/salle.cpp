#include "NKRenderer/NkRenderer.h"
#include "NKRenderer/Tools/Render3D/NkRender3D.h"
#include "NKRenderer/Mesh/NkMeshSystem.h"

using namespace nkentseu;
using namespace nkentseu::renderer;

void ConstruireSalle(NkRendererConfig& cfg, NkRender3D* r3d, NkMeshSystem* meshes) {
    cfg.subsystems = NK_SS_RENDER3D;

    // Sol (4m x 4m)
    {
        NkDrawCall3D sol{};
        sol.mesh = meshes->GetPlane();
        sol.transform = NkMat4f::Translate({ 0.f, 0.f, 0.f }) * NkMat4f::Scale({ 4.f, 1.f, 4.f });
        sol.aabb = { { -2.f, 0.f, -2.f }, { 2.f, 0.01f, 2.f } };
        r3d->Submit(sol);
    }
    // 4 murs (hauteur 2.5m, epaisseur 0.10m) + plafond
    const NkVec3f pos[5] = {
        { 0.f, 1.25f, -2.05f }, { 0.f, 1.25f, 2.05f },
        { -2.05f, 1.25f, 0.f }, { 2.05f, 1.25f, 0.f },
        { 0.f, 2.55f, 0.f }
    };
    const NkVec3f scl[5] = {
        { 4.2f, 2.5f, 0.10f }, { 4.2f, 2.5f, 0.10f },
        { 0.10f, 2.5f, 4.0f }, { 0.10f, 2.5f, 4.0f },
        { 4.2f, 0.10f, 4.2f }
    };
    for (int i = 0; i < 5; ++i) {
        NkDrawCall3D dc{};
        dc.mesh = meshes->GetCube();
        dc.transform = NkMat4f::Translate(pos[i]) * NkMat4f::Scale(scl[i]);
        dc.aabb = { { pos[i].x - scl[i].x * 0.5f, pos[i].y - scl[i].y * 0.5f, pos[i].z - scl[i].z * 0.5f },
                    { pos[i].x + scl[i].x * 0.5f, pos[i].y + scl[i].y * 0.5f, pos[i].z + scl[i].z * 0.5f } };
        r3d->Submit(dc);
    }
}
