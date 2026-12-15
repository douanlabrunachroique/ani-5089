# Démonstration 2 — L'inversion qui ment

## Résultat obtenu
En passant une matrice dégénérée (par exemple deux lignes colinéaires) à l'inversion générale de Gauss-Jordan sans vérification, ou avec un pivot nul, soit la fonction échoue silencieusement (sans message), soit elle divise par une valeur proche de zéro (`1e-16`), produisant une matrice remplie de `inf`, `-nan` ou de coefficients géants (`1e16`).

## Réponses
1. **Ce qui rend mathématiquement cette matrice non inversible :** son **déterminant est nul** ($\det(M) = 0$), ce qui signifie que ses colonnes (ou lignes) sont linéairement dépendantes et qu'elle écrase au moins une dimension de l'espace.
2. **Ce que l'utilisateur verrait dans un casque :** si cette matrice est utilisée comme matrice de vue, l'utilisateur verrait soit un **écran noir / gelé** (tous les sommets projetés en `NaN` ou à l'infini) indéfiniment tant que la matrice reste dégénérée, soit une scène brutalement aplatie ou inversée. Ce bug est **plus grave** qu'un plantage car le programme continue de tourner sans signaler d'erreur, masquant la cause réelle.
3. **Ce que je ferais pour qu'il parle :** vérifier systématiquement `std::abs(pivot) < 1e-12` (ou `std::abs(det) < 1e-12`), journaliser une erreur explicite (`[ERR] Matrice de vue non inversible (determinant nul)`) et refuser silencieusement l'opération en conservant la dernière matrice valide ou l'identité.
