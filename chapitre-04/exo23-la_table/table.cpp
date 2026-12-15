#include "NKRenderer/Tools/Render3D/NkRender3D.h"

using namespace nkentseu;
using namespace nkentseu::renderer;

void SubmitTable(NkRender3D* r3d, NkMeshSystem* meshes) {
    // Plateau : 1.20m (x) x 0.05m (y) x 0.80m (z), centre x=0.60, z=0.70, face sup a y=0.75 -> centre y=0.725
    {
        NkDrawCall3D top{};
        top.mesh = meshes->GetCube();
        top.transform = NkMat4f::Translate({ 0.60f, 0.725f, 0.70f }) * NkMat4f::Scale({ 1.20f, 0.05f, 0.80f });
        top.aabb = { { 0.0f, 0.70f, 0.30f }, { 1.20f, 0.75f, 1.10f } };
        top.tint = { 0.55f, 0.35f, 0.20f };
        r3d->Submit(top);
    }

    // 4 pieds : section 0.06m x 0.06m, hauteur 0.70m (de y=0 a y=0.70), centre y=0.35
    const float dx = 0.60f - 0.03f;
    const float dz = 0.40f - 0.03f;
    const float ox[4] = { -dx, dx, -dx, dx };
    const float oz[4] = { -dz, -dz, dz, dz };
    for (int i = 0; i < 4; ++i) {
        NkDrawCall3D leg{};
        leg.mesh = meshes->GetCube();
        leg.transform = NkMat4f::Translate({ 0.60f + ox[i], 0.35f, 0.70f + oz[i] }) * NkMat4f::Scale({ 0.06f, 0.70f, 0.06f });
        leg.aabb = { { 0.60f + ox[i] - 0.03f, 0.0f, 0.70f + oz[i] - 0.03f },
                     { 0.60f + ox[i] + 0.03f, 0.70f, 0.70f + oz[i] + 0.03f } };
        leg.tint = { 0.40f, 0.25f, 0.14f };
        r3d->Submit(leg);
    }
}
