# Démonstration 1 — Le budget au tableau

## 1. Premier jet de mémoire (sur 20 ms)
```
[Capteurs: 2ms][Notre code: 10ms][Transmission: 4ms][Composition: 2ms][Affichage: 2ms] = 20 ms
```

## 2. Valeurs réelles corrigées (90 Hz -> 11.1 ms)
```
|== Capteurs (1-2 ms) ==|== Code (3.1 ms) ==|== Transm. (2-3 ms) ==|= Comp. (1-2 ms) =|= Aff. (1-2 ms) =|
```
- **Sources :** Michael Abrash (*Why Virtual Reality Isn't Yet Indistinguishable from Reality*), documentation Oculus ATW, spécification OpenXR 90 Hz.

## 3. Réponses aux questions
- **Combien de millisecondes reste-t-il pour votre code ?** À 90 Hz (11,1 ms), une fois les ~8 ms fixes retirées, il reste **3,1 ms** pour notre code.
- **Ce nombre est-il une moyenne ou un plafond ?** C'est un **plafond** strict : si le code tient le budget 19 images sur 20, la 20e image rate sa fenêtre d'affichage et provoque un saut/saccade visible dans le casque, ce qui impose d'écrire une boucle sans allocations dynamiques ni pics imprévisibles.
