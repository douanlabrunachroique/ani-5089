# Exercice 10 — Les trois espaces, dessinés

```
Vue de cote (piece) :

  ^ Y (haut)
  |
  |        [Tete / VIEW] (0, 1.70, 0)  --->  table a 0.80 m devant les yeux
  |           O                             (y = 1.70 m, z = -0.80 m)
  |          /|\
  |         / | \
  |           |          [Table LOCAL]
  |          / \         +---------+  (0, 0.80, -0.80) en STAGE
  |_________/___\________|_________|__________________________________> -Z (avant)
  |
  +-- Origine STAGE (0, 0, 0) : au sol, sous les pieds de l'utilisateur
  +-- Origine LOCAL (0, 1.70, 0) : a la hauteur des yeux au demarrage
  +-- Origine VIEW  (pose courante de la tete) : suit la tete en temps reel

Placement d'une table a 80 cm (0.80 m) dans chacun des trois espaces :
1. En STAGE (y = 0 au sol) : la table est posee au sol a 80 cm devant l'utilisateur (y = 0, z = -0.80).
2. En LOCAL (y = 0 a hauteur des yeux) : la table a 80 cm en avant (z = -0.80, y = 0) flotte a hauteur des yeux (1.70 m du sol).
3. En VIEW (repere de la tete) : la table a 80 cm devant (z = -0.80) est collee au regard et suit chaque mouvement de la tete.
```
