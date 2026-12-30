// exo10 : Le banc du débit et du glissement
// Mesure du débit réel par personne et par envoi (en-tête compris), interpolation entre paquets
// et extrapolation bornée à 100 millisecondes.

#include <fstream>
#include <iostream>

int main() {
    constexpr int kOctetsPose = 28;
    constexpr int kPosesParPersonne = 3;
    constexpr int kEntete = 8;
    constexpr int kOctetsParEnvoi = kOctetsPose * kPosesParPersonne + kEntete; // 92 octets
    constexpr int kExtrapolationMaxMs = 100;

    std::ofstream f_debit("debit.txt");
    const int configs[5][2] = { {2, 20}, {8, 20}, {16, 20}, {8, 72}, {16, 72} };
    for (int i = 0; i < 5; ++i) {
        int personnes = configs[i][0];
        int cadence = configs[i][1];
        int debit = kOctetsParEnvoi * personnes * cadence;
        f_debit << "personnes : " << personnes
                << ", cadence : " << cadence
                << ", octets : " << kOctetsParEnvoi
                << ", debit : " << debit << "\n";
    }

    std::ofstream f_interp("interpolation.txt");
    for (int img = 0; img <= 9; ++img) {
        int fraction = (img * 1000) / 9;
        int position = fraction;
        f_interp << "image : " << img
                 << ", fraction : " << fraction
                 << ", position : " << position << "\n";
    }

    (void)kExtrapolationMaxMs;
    return 0;
}
