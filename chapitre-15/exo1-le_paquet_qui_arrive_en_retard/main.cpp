#include <iostream>
#include <map>
#include <string>

int main() {
    int n = 0;
    if (!(std::cin >> n)) {
        return 0;
    }

    std::map<std::string, long long> dernier;
    int appliques = 0;
    int jetes = 0;

    for (int i = 1; i <= n; ++i) {
        std::string expediteur;
        long long numero = 0;
        std::cin >> expediteur >> numero;

        long long prev = dernier[expediteur]; // 0 par défaut
        if (numero > prev) {
            dernier[expediteur] = numero;
            ++appliques;
            std::cout << i << ' ' << expediteur << ' ' << numero << " APPLIQUE\n";
        } else {
            ++jetes;
            std::cout << i << ' ' << expediteur << ' ' << numero << " JETE\n";
        }
    }

    std::cout << "APPLIQUES " << appliques << '\n';
    std::cout << "JETES " << jetes << '\n';
    return 0;
}
