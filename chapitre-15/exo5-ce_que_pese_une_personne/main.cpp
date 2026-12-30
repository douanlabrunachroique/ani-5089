#include <iostream>
#include <string>

int main() {
    long long octets_pose = 0;
    long long poses_par_personne = 0;
    long long entete = 0;
    int n = 0;
    if (!(std::cin >> octets_pose >> poses_par_personne >> entete >> n)) {
        return 0;
    }

    long long poids = octets_pose * poses_par_personne + entete;
    long long maximum = 0;
    long long minimum = 0;

    for (int i = 0; i < n; ++i) {
        std::string nom;
        long long personnes = 0;
        long long cadence = 0;
        std::cin >> nom >> personnes >> cadence;

        long long debit = poids * personnes * cadence;
        long long ko_centiemes = debit * 100 / 1024;

        if (i == 0) {
            maximum = debit;
            minimum = debit;
        } else {
            if (debit > maximum) maximum = debit;
            if (debit < minimum) minimum = debit;
        }

        std::cout << nom << ' ' << poids << ' ' << debit << ' ' << ko_centiemes << '\n';
    }

    long long rapport = (n == 0 || minimum == 0) ? 0 : (maximum * 100 / minimum);
    std::cout << "MAXIMUM " << maximum << '\n';
    std::cout << "RAPPORT " << rapport << '\n';
    return 0;
}
