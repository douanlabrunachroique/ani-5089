#include "NKImage/Core/NkImage.h"
#include "NKRenderer/NkRenderer.h"
#include "NKRenderer/Materials/NkMaterial.h"
#include <cstdio>

using namespace nkentseu;
using namespace nkentseu::renderer;

int main() {
    NkImage img;
    bool ok = img.Load("murs/nexistepas.png");
    std::printf("charge : %d, valide : %d, largeur : %d, hauteur : %d\n",
                ok ? 1 : 0, img.IsValid() ? 1 : 0, img.Width(), img.Height());

    // Chargement comme texture sur un mur de la salle
    // auto tex = renderer->GetTextures()->Load("murs/nexistepas.png");
    // auto mat = NkMaterial::Create(renderer->GetMaterials(), NkMaterialType::NK_PBR_METALLIC);
    // mat->SetAlbedoMap(tex);
    // dc.material = mat->GetInstHandle();
    return 0;
}
