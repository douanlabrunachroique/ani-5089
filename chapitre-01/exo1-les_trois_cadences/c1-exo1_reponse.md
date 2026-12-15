# Exercice 1 — Les trois cadences

| Cadence | Durée d'une image (ms) | Temps fixe (capteurs, transmission, composition, affichage) | Temps restant pour notre code |
| :--- | :--- | :--- | :--- |
| **72 Hz** | `1000 / 72 = 13.9 ms` | `8.0 ms` | **`5.9 ms`** |
| **90 Hz** | `1000 / 90 = 11.1 ms` | `8.0 ms` | **`3.1 ms`** |
| **120 Hz** | `1000 / 120 = 8.3 ms` | `8.0 ms` | **`0.3 ms`** |

- À **72 Hz**, il reste **5,9 ms** pour le code de rendu et de simulation.
- À **90 Hz**, il reste **3,1 ms**.
- À **120 Hz**, il ne reste que **0,3 ms** (presque rien sans reprojection ou pipeline très léger).
