// exo9 : Le menu qu'on porte au poignet
// Menu attaché à la paume de la main gauche par composition de poses, affiché selon le produit scalaire
// entre la normale de la paume et la direction du regard. Pointage par pose de visée de la main droite.

#include "NKMath/NkFunctions.h"
#include "NKXR/NKXR.h"

using namespace nkentseu;
namespace nkxr = nkentseu::xr;

struct Pose {
    NkVec3f position;
    NkQuatf orientation;
};

static Pose ComposerPoses(const Pose &parent, const Pose &local) {
    return {
        parent.position + parent.orientation * local.position,
        parent.orientation * local.orientation
    };
}

static float32 ProduitScalaire(const NkVec3f &a, const NkVec3f &b) {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

int main() {
    // Pose de la paume gauche et pose locale du menu légèrement au-dessus (+8 cm en Y)
    Pose paumeGauche = { { -0.22f, 1.32f, -0.35f }, NkQuatf::Identity() };
    Pose decalageMenu = { { 0.0f, 0.08f, 0.0f }, NkQuatf::Identity() };
    Pose poseMenu = ComposerPoses(paumeGauche, decalageMenu);

    // Normale de la paume et direction du regard depuis la tête
    NkVec3f normalePaume = paumeGauche.orientation * NkVec3f{ 0.f, 1.f, 0.f };
    NkVec3f directionRegard = NkVec3f{ 0.f, 0.f, -1.f };
    constexpr float32 kSeuilProduitScalaire = 0.65f;

    // Le menu n'est visible que lorsque la paume est tournée vers le visage
    bool menuVisible = ProduitScalaire(normalePaume, directionRegard * -1.f) > kSeuilProduitScalaire;

    // Pointage avec la pose de visée (aim pose) de la main droite, jamais la pose de paume
    Pose viseeDroite = { { 0.20f, 1.30f, -0.30f }, NkQuatf::Identity() };
    NkVec3f origineRayon = viseeDroite.position;
    NkVec3f directionRayon = viseeDroite.orientation * NkVec3f{ 0.f, 0.f, -1.f };

    (void)poseMenu;
    (void)menuVisible;
    (void)origineRayon;
    (void)directionRayon;
    return 0;
}
