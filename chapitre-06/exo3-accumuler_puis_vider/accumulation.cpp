// Symptom: La camera continue de tourner toute seule apres l'arret de la souris.
// Cause:   NkInput.MouseRawDeltaX() conserve le dernier delta brut au lieu de revenir a zero.
// Proof:   En lisant MouseRawDeltaX() a chaque image, raw reste non nul et yaw derive a vitesse constante.
// Fix:     Accumuler les NkMouseRawEvent dans la pompe d'evenements, lire la somme une fois par image, puis la vider.

#include "NKEvent/NkEventDispatcher.h"
#include "NKEvent/NkMouseEvent.h"
#include "NKTime/NkChrono.h"
#include <cstdio>

using namespace nkentseu;

struct AccumulateurSouris {
    int dx = 0;
    int dy = 0;

    void SurEvenement(const NkEvent* ev) {
        if (const auto* m = ev->As<NkMouseRawEvent>()) {
            dx += m->GetDeltaX();
            dy += m->GetDeltaY();
        }
    }
};

void BoucleTroisVersions(AccumulateurSouris& acc, float sens) {
    static float yawRead = 0.f, yawEmptied = 0.f, yawNotEmptied = 0.f;
    static int sumNotEmptied = 0;

    // 1. Lecture directe du module (fautive)
    yawRead += NkInput.MouseRawDeltaX() * sens;

    // 2. Accumule puis vide (correcte)
    yawEmptied += acc.dx * sens;
    acc.dx = 0;
    acc.dy = 0;

    // 3. Accumule sans vider (fautive aussi)
    sumNotEmptied += NkInput.MouseRawDeltaX();
    yawNotEmptied += sumNotEmptied * sens;
}
