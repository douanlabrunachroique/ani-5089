# Exercice 11 — Le monde à la mauvaise échelle

## Code C++
```cpp
#include <iomanip>
#include <iostream>

int main() {
    double facteur = 1.0;
    if (!(std::cin >> facteur)) return 1;

    double largeurSalle = 4.0 * facteur;
    double longueurSalle = 5.0 * facteur;
    double hauteurPlafond = 2.5 * facteur;
    double hauteurTable = 0.75 * facteur;
    double hauteurChaise = 0.45 * facteur;

    std::cout << std::fixed << std::setprecision(2);
    std::cout << "Salle   : " << largeurSalle << "m x " << longueurSalle << "m x " << hauteurPlafond << "m\n";
    std::cout << "Table   : " << hauteurTable << "m\n";
    std::cout << "Chaise  : " << hauteurChaise << "m\n";
    return 0;
}
```

## Trois descriptions (trois personnes, trois facteurs differents)
1. **Personne A (facteur 0.7) :** « La piece parait toute petite, comme une maison de poupee ou une cabine ; le plafond semble bas et la table arrive a peine aux genoux. »
2. **Personne B (facteur 1.0) :** « Les proportions sont naturelles, la table et la chaise ont une taille normale de salle de cours. »
3. **Personne C (facteur 1.4) :** « Tout semble immense, j'ai l'impression d'etre un enfant devant une table geante qui m'arrive presque a la poitrine. »
