#include <iostream>
#include <string>

static std::string nature_donnee(const std::string& donnee) {
    if (donnee == "POSE_TETE" || donnee == "POSE_MAINS") {
        return "ETAT";
    }
    if (donnee == "OBJET_PRIS" || donnee == "MUR_POSE" || donnee == "ARRIVEE") {
        return "EVENEMENT";
    }
    return "INCONNUE";
}

int main() {
    int n = 0;
    if (!(std::cin >> n)) {
        return 0;
    }

    int fautes = 0;
    int correctes = 0;

    for (int i = 0; i < n; ++i) {
        std::string donnee, canal;
        std::cin >> donnee >> canal;

        std::string nature = nature_donnee(donnee);
        std::string verdict;
        if (nature == "INCONNUE") {
            verdict = "INCONNU";
        } else if (nature == "ETAT" && canal == "FIABLE") {
            verdict = "TROP CHER";
            ++fautes;
        } else if (nature == "EVENEMENT" && canal == "NON_FIABLE") {
            verdict = "PERDU UN JOUR";
            ++fautes;
        } else {
            verdict = "OK";
            ++correctes;
        }

        std::cout << donnee << ' ' << nature << ' ' << verdict << '\n';
    }

    std::cout << "FAUTES " << fautes << '\n';
    std::cout << "CORRECTES " << correctes << '\n';
    return 0;
}
