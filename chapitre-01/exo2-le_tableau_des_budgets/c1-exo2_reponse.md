# Exercice 2 — Le tableau des budgets

| Étape | Valeur mesurée | Source |
| :--- | :--- | :--- |
| 1. Lecture des capteurs (IMU + caméra) | ~1 à 2 ms (IMU 1000 Hz, pose prédite) | Documentation Oculus / Meta Quest & Abrash (Valve/Oculus) |
| 2. Votre code (simulation + rendu des deux yeux) | ~3 à 5 ms (selon budget 90 Hz : 11,1 ms total) | Spécification cible 90 Hz / OpenXR |
| 3. Transmission (USB / Wi-Fi / DisplayPort) | ~2 à 4 ms (filaire DisplayPort) / ~5 à 15 ms (sans fil) | Valeur exacte non publiée par les constructeurs pour chaque modèle (introuvable de façon universelle) |
| 4. Composition (Timewarp / Spacewarp) | ~1 à 2 ms | Documentation Oculus ATW (Asynchronous Timewarp) |
| 5. Affichage (balayage + persistance OLED/LCD) | ~0,3 à 2 ms (low persistence) | Michael Abrash, *Why Virtual Reality Isn't (Yet) Indistinguishable from Reality* |
