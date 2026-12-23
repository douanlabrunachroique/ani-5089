#include <iostream>
#include <string>

static int categorie_son(const std::string& son) {
    if (son == "PORTE_QUI_GRINCE" || son == "PAS_DANS_LE_COULOIR" || son == "PLUIE") {
        return 1; // doit être spatialisé
    }
    if (son == "MUSIQUE_AMBIANCE" || son == "CLIC_INTERFACE" || son == "VOIX_NARRATION") {
        return 0; // ne doit pas être spatialisé
    }
    return -1; // inconnu
}

int main() {
    long long taille_salle = 0;
    int n = 0;
    if (!(std::cin >> taille_salle >> n)) {
        return 0;
    }

    int fautes = 0;
    int correctes = 0;

    for (int i = 0; i < n; ++i) {
        std::string son;
        int spatialise = 0;
        long long portee = 0;
        std::cin >> son >> spatialise >> portee;

        int cat = categorie_son(son);
        std::string verdict;
        if (cat == -1) {
            verdict = "INCONNU";
        } else if (cat == 1 && spatialise == 0) {
            verdict = "A SPATIALISER";
            ++fautes;
        } else if (cat == 0 && spatialise == 1) {
            verdict = "SPATIALISE A TORT";
            ++fautes;
        } else if (cat == 1 && portee > 5 * taille_salle) {
            verdict = "PORTEE TROP GRANDE";
            ++fautes;
        } else {
            verdict = "OK";
            ++correctes;
        }

        std::cout << son << ' ' << verdict << '\n';
    }

    std::cout << "FAUTES " << fautes << '\n';
    std::cout << "CORRECTES " << correctes << '\n';
    return 0;
}
