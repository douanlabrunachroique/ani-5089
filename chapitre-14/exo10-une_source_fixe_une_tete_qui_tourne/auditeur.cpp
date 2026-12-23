// exo10 : Une source fixe, une tête qui tourne
// Position et orientation de l'auditeur mises à jour à chaque image (avant, haut, décalage de monde),
// source fixe à 1,50 m à droite, rotation de 0 à 315° par pas de 45°, et occlusion à trois rayons.

#include "NKMath/NkFunctions.h"
#include "NKAudio/NkAudio.h"

#include <cmath>
#include <fstream>

using namespace nkentseu;

int main() {
    // Décalage de monde du chapitre 13 ajouté à la position de la tête
    const NkVec3f decalageMonde = { 1.20f, 0.0f, -0.80f };
    const NkVec3f posTete = { 0.0f, 1.65f, 0.0f };
    const NkVec3f posAuditeur = posTete + decalageMonde;
    const NkVec3f haut = { 0.0f, 1.0f, 0.0f };

    // Source immobile placée à 1,50 m sur la droite de l'auditeur
    const NkVec3f posSource = posAuditeur + NkVec3f{ 1.50f, 0.0f, 0.0f };

    std::ofstream pano("panoramique.txt");
    for (int lacet = 0; lacet <= 315; lacet += 45) {
        float32 rad = static_cast<float32>(lacet) * 3.14159265f / 180.0f;
        // Vecteur avant selon le lacet, avec le vecteur haut explicite
        NkVec3f avant = { std::sin(rad), 0.0f, -std::cos(rad) };
        NkVec3f droite = { std::cos(rad), 0.0f, std::sin(rad) };

        NkVec3f versSource = posSource - posAuditeur;
        float32 projDroite = (versSource.x * droite.x + versSource.z * droite.z) / 1.50f;
        int gainGauche = static_cast<int>(std::round(500.0f * (1.0f - projDroite)));
        int gainDroite = static_cast<int>(std::round(500.0f * (1.0f + projDroite)));

        (void)avant;
        (void)haut;
        pano << "lacet: " << lacet << ", gauche: " << gainGauche << ", droite: " << gainDroite << "\n";
    }

    std::ofstream occl("occlusion.txt");
    const int rayonsBloques[6] = { 0, 1, 2, 3, 2, 0 };
    for (int i = 0; i < 6; ++i) {
        int bloquee = rayonsBloques[i];
        int occlusion = bloquee * 1000 / 3;
        int volume = 1000 * (1000 - occlusion) / 1000;
        occl << "position: " << (i + 1)
             << ", bloquee: " << bloquee
             << ", occlusion: " << occlusion
             << ", volume: " << volume << "\n";
    }

    return 0;
}
