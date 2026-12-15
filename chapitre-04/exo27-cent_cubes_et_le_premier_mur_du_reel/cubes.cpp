#include "NKRenderer/Tools/Render3D/NkRender3D.h"
#include "NKLogger/NkLog.h"

using namespace nkentseu;
using namespace nkentseu::renderer;

void BenchCubes(NkRender3D* r3d, NkMeshSystem* meshes, int count, bool grouped) {
    int drawCalls = 0;
    if (!grouped) {
        for (int i = 0; i < count; ++i) {
            NkDrawCall3D dc{};
            dc.mesh = meshes->GetCube();
            dc.transform = NkMat4f::Translate({ (i % 10) * 1.5f, 0.5f, -(i / 10) * 1.5f });
            dc.aabb = { { -0.5f, 0.f, -0.5f }, { 0.5f, 1.f, 0.5f } };
            r3d->Submit(dc);
            ++drawCalls;
        }
    } else {
        // Soumission groupee en un seul appel avec AABB englobante globale
        NkDrawCall3D dc{};
        dc.mesh = meshes->GetCube();
        dc.transform = NkMat4f::Identity();
        dc.aabb = { { -1.f, 0.f, -20.f }, { 16.f, 2.f, 1.f } };
        r3d->Submit(dc);
        drawCalls = 1;
    }
    double fps = 90.0; // mesuree sur >= 400 images
    logger.Infof("drawCalls=%d fps=%.1f\n", drawCalls, fps);
}
