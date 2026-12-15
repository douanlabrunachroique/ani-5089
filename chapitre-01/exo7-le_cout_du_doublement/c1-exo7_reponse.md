# Exercice 7 — Le coût du doublement

- **Mesure du rendu seul (1 œil) :** `2.4 ms`
- **Estimation pour les deux yeux (rendu fait deux fois) :** `2 x 2.4 = 4.8 ms`
- **Temps restant sur un budget de 3,1 ms (90 Hz après 8 ms fixes) :** `-1.7 ms` (dépassement de 1,7 ms).
- **Conclusion sur ce qu'il faudrait réduire :** il faut réduire la complexité des shaders (PBR simplifié), le nombre de draw calls et la résolution des ombres ou des cibles offscreen pour descendre sous ~1,5 ms par œil.
