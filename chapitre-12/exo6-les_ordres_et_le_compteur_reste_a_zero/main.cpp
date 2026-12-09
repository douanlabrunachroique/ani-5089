#include <algorithm>
#include <iostream>
#include <string>

int main() {
    int n = 0;
    if (!(std::cin >> n)) {
        return 0;
    }

    long long economises = 0;
    long long suspectes = 0;

    for (int i = 0; i < n; ++i) {
        std::string nom;
        long long objets = 0;
        long long groupes = 0;
        long long elimines = 0;
        std::cin >> nom >> objets >> groupes >> elimines;

        long long restants = std::max(0LL, objets - elimines);
        long long sans = restants * 2;
        long long avec = std::min(groupes, restants) * 2;

        economises += (sans - avec);

        std::string verdict = (elimines == 0) ? "AABB ABSENTES" : "OK";
        if (elimines == 0) {
            ++suspectes;
        }

        std::cout << nom << ' ' << restants << ' ' << sans << ' ' << avec << ' ' << verdict << '\n';
    }

    std::cout << "ECONOMISES " << economises << '\n';
    std::cout << "SUSPECTES " << suspectes << '\n';

    return 0;
}
