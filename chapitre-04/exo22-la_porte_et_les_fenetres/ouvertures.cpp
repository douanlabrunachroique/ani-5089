#include "NKRenderer/Tools/Render3D/NkRender3D.h"

using namespace nkentseu;
using namespace nkentseu::renderer;

void SubmitOuvertures(NkRender3D* r3d, NkMeshSystem* meshes) {
    // Salle : 4m x 4m x 2.50m, murs epaisseur 0.10m
    // Mur du fond : centre z = -2.05, face interne z = -2.00
    // Porte : 0.90m x 2.00m, posee au sol, dans le mur du fond, centre x = -0.70
    // Decalee de 1 cm vers l'interieur (z = -1.99) pour eviter le z-fighting
    {
        NkDrawCall3D porte{};
        porte.mesh = meshes->GetCube();
        porte.transform = NkMat4f::Translate({ -0.70f, 1.00f, -1.99f }) * NkMat4f::Scale({ 0.90f, 2.00f, 0.02f });
        porte.aabb = { { -1.15f, 0.0f, -2.00f }, { -0.25f, 2.00f, -1.98f } };
        porte.tint = { 0.45f, 0.28f, 0.15f };
        r3d->Submit(porte);
    }

    // Deux fenetres : 1.20m x 1.00m, dans le mur gauche (face interne x = -2.00)
    // Centres z = -0.90 et z = +0.90, hauteur centre y = 1.40m
    // Decalees de 1 cm vers l'interieur (x = -1.99)
    const float zs[2] = { -0.90f, 0.90f };
    for (float z : zs) {
        NkDrawCall3D fen{};
        fen.mesh = meshes->GetCube();
        fen.transform = NkMat4f::Translate({ -1.99f, 1.40f, z }) * NkMat4f::Scale({ 0.02f, 1.00f, 1.20f });
        fen.aabb = { { -2.00f, 0.90f, z - 0.60f }, { -1.98f, 1.90f, z + 0.60f } };
        fen.tint = { 0.65f, 0.85f, 0.95f };
        r3d->Submit(fen);
    }
}
