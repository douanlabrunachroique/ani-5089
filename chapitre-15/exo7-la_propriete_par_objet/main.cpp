#include <iostream>
#include <map>
#include <string>

int main() {
    std::string hote;
    int n = 0;
    if (!(std::cin >> hote >> n)) {
        return 0;
    }

    std::map<std::string, std::string> proprietaire;
    int refus = 0;

    for (int i = 1; i <= n; ++i) {
        std::string acteur, action, objet;
        std::cin >> acteur >> action >> objet;

        if (proprietaire.find(objet) == proprietaire.end()) {
            proprietaire[objet] = hote;
        }
        const std::string& prop = proprietaire[objet];

        std::string verdict;
        if (action == "SAISIR") {
            if (prop == hote) {
                proprietaire[objet] = acteur;
                verdict = "ACCORDE";
            } else if (prop == acteur) {
                verdict = "DEJA A VOUS";
                ++refus;
            } else {
                verdict = "TENU PAR " + prop;
                ++refus;
            }
        } else { // LACHER
            if (prop == acteur) {
                proprietaire[objet] = hote;
                verdict = "RENDU";
            } else {
                verdict = "PAS A VOUS";
                ++refus;
            }
        }

        std::cout << i << ' ' << acteur << ' ' << action << ' ' << objet << ' ' << verdict << '\n';
    }

    int libres = 0;
    for (const auto& kv : proprietaire) {
        if (kv.second == hote) {
            ++libres;
        }
    }

    std::cout << "REFUS " << refus << '\n';
    std::cout << "LIBRES " << libres << '\n';
    return 0;
}
