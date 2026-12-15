#include <iostream>
#include <string>

struct ReglagesConfortVR {
    // 1. Deplacement : teleportation par defaut, continu en option
    enum class ModeDeplacement { Teleportation, Continu };
    // 2. Rotation : par crans par defaut, continue en option
    enum class ModeRotation { ParCrans, Continue };

    ModeDeplacement deplacement = ModeDeplacement::Teleportation;
    ModeRotation rotation = ModeRotation::ParCrans;
    // 3. Angle des crans de rotation (en degres)
    int angleCransDegres = 45;
    // 4. Vignettage de confort actif par defaut
    bool vignettageActif = true;
};

static const char* NomDeplacement(ReglagesConfortVR::ModeDeplacement m) {
    return (m == ReglagesConfortVR::ModeDeplacement::Teleportation) ? "Teleportation" : "Continu";
}

static const char* NomRotation(ReglagesConfortVR::ModeRotation r) {
    return (r == ReglagesConfortVR::ModeRotation::ParCrans) ? "Par crans" : "Continue";
}

// Propose les quatre reglages AVANT le lancement de la premiere experience.
ReglagesConfortVR ProposerReglagesAvantPremiereExperience() {
    ReglagesConfortVR r;

    std::cout << "=== Reglages de confort (proposes avant la premiere experience) ===\n";
    std::cout << "Valeurs par defaut pour le plus sensible :\n";
    std::cout << "  1. Deplacement   : " << NomDeplacement(r.deplacement) << " (1 = Teleportation, 2 = Continu)\n";
    std::cout << "  2. Rotation      : " << NomRotation(r.rotation) << " (1 = Par crans, 2 = Continue)\n";
    std::cout << "  3. Angle crans   : " << r.angleCransDegres << " degres (ex: 30, 45, 60)\n";
    std::cout << "  4. Vignettage    : " << (r.vignettageActif ? "Actif" : "Inactif") << " (1 = Actif, 0 = Inactif)\n";

    int choixDep = 1;
    int choixRot = 1;
    int choixAngle = 45;
    int choixVig = 1;

    std::cout << "\nChoix deplacement [1]: ";
    if (std::cin >> choixDep && choixDep == 2) {
        r.deplacement = ReglagesConfortVR::ModeDeplacement::Continu;
    }

    std::cout << "Choix rotation [1]: ";
    if (std::cin >> choixRot && choixRot == 2) {
        r.rotation = ReglagesConfortVR::ModeRotation::Continue;
    }

    std::cout << "Choix angle des crans en degres [45]: ";
    if (std::cin >> choixAngle && choixAngle > 0 && choixAngle <= 90) {
        r.angleCransDegres = choixAngle;
    }

    std::cout << "Choix vignettage [1]: ";
    if (std::cin >> choixVig && choixVig == 0) {
        r.vignettageActif = false;
    }

    std::cout << "\nReglages retenus avant experience : "
              << "deplacement=" << NomDeplacement(r.deplacement)
              << ", rotation=" << NomRotation(r.rotation)
              << ", angle_crans=" << r.angleCransDegres << " deg"
              << ", vignettage=" << (r.vignettageActif ? "actif" : "inactif") << "\n";

    return r;
}

int main() {
    ReglagesConfortVR reglages = ProposerReglagesAvantPremiereExperience();
    (void)reglages;
    return 0;
}
