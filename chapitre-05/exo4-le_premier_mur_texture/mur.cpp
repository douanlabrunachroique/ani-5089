#include "NKRenderer/NkRenderer.h"
#include "NKRenderer/Materials/NkMaterial.h"
#include "NKRenderer/Tools/Render3D/NkRender3D.h"

using namespace nkentseu;
using namespace nkentseu::renderer;

// Chargee une seule fois avant la boucle
NkMaterialHandle ChargerMateriauMur(NkRenderer* renderer) {
    auto tex = renderer->GetTextures()->Load("murs/beton.png");
    auto mat = NkMaterial::Create(renderer->GetMaterials(), NkMaterialType::NK_PBR_METALLIC);
    mat->SetAlbedoMap(tex);
    mat->SetTriplanarTileSize(1.0f);
    return mat->GetInstHandle();
}

void PaveAvecMateriau(NkRender3D* r3d, NkMeshSystem* meshes, NkVec3f pos, NkVec3f taille, NkMaterialHandle mat) {
    NkDrawCall3D dc{};
    dc.mesh = meshes->GetCube();
    dc.transform = NkMat4f::Translate(pos) * NkMat4f::Scale(taille);
    dc.aabb = { { pos.x - taille.x * 0.5f, pos.y - taille.y * 0.5f, pos.z - taille.z * 0.5f },
                { pos.x + taille.x * 0.5f, pos.y + taille.y * 0.5f, pos.z + taille.z * 0.5f } };
    dc.material = mat;
    r3d->Submit(dc);
}
