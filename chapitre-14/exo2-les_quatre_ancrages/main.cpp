#include <iostream>
#include <string>

static std::string ancrage_recommande(const std::string& nature) {
    if (nature == "LIEU") return "MONDE";
    if (nature == "EMPORTE") return "CORPS";
    if (nature == "CONSULTE") return "MAIN";
    if (nature == "ALERTE_BREVE") return "TETE";
    return "INCONNU";
}

int main() {
    int n = 0;
    if (!(std::cin >> n)) {
        return 0;
    }

    int se_derobent = 0;
    int bien_placees = 0;

    for (int i = 0; i < n; ++i) {
        std::string info, nature, ancrage;
        std::cin >> info >> nature >> ancrage;

        std::string reco = ancrage_recommande(nature);
        std::string verdict;
        if (reco == "INCONNU") {
            verdict = "INCONNU";
        } else if (ancrage == reco) {
            verdict = "OK";
            ++bien_placees;
        } else if (ancrage == "TETE") {
            verdict = "SE DEROBE";
            ++se_derobent;
        } else {
            verdict = "MAUVAIS ANCRAGE";
        }

        std::cout << info << ' ' << reco << ' ' << verdict << '\n';
    }

    std::cout << "SE DEROBENT " << se_derobent << '\n';
    std::cout << "BIEN PLACEES " << bien_placees << '\n';
    return 0;
}
