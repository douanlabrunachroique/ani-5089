// exo9 : Trois cubes et une couleur
// Chaque participant distant est dessiné par trois cubes (tête aplatie avec repère avant, deux mains allongées),
// avec une couleur par participant, en filtrant son propre identifiant.

#include <iostream>
#include <map>
#include <string>

struct Vec3 {
    float x, y, z;
};

struct Participant {
    std::string id;
    Vec3 tete;
    Vec3 main_gauche;
    Vec3 main_droite;
    float r, g, b;
};

int main() {
    const std::string mon_id = "machine-a";
    std::map<std::string, Participant> participants;

    // Filtrage de son propre identifiant avant tout dessin
    auto traiter_paquet = [&](const std::string& exp, Vec3 tete, Vec3 mg, Vec3 md) {
        if (exp == mon_id) {
            return; // Ne jamais se dessiner soi-même
        }
        if (participants.find(exp) == participants.end()) {
            participants[exp] = { exp, tete, mg, md, 0.2f, 0.7f, 0.95f };
        } else {
            participants[exp].tete = tete;
            participants[exp].main_gauche = mg;
            participants[exp].main_droite = md;
        }
    };

    traiter_paquet("machine-a", { 0.f, 1.6f, 0.f }, { -0.2f, 1.2f, -0.3f }, { 0.2f, 1.2f, -0.3f });
    traiter_paquet("machine-b", { 0.f, 1.6f, -2.f }, { -0.2f, 1.2f, -1.7f }, { 0.2f, 1.2f, -1.7f });
    return 0;
}
