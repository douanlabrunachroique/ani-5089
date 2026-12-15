#include "NKMath/NkMat4.h"

using namespace nkentseu::math;

NkMat4f PoserAuSol(NkVec3f taille, float x, float z) {
    return NkMat4f::Translate({ x, taille.y * 0.5f, z }) * NkMat4f::Scale(taille);
}

NkMat4f PoserSurTable(NkVec3f taille, float x, float z) {
    return NkMat4f::Translate({ x, 0.75f + taille.y * 0.5f, z }) * NkMat4f::Scale(taille);
}

void ConstruireSalleAvecHelpers() {
    NkMat4f murFond   = PoserAuSol({ 4.0f, 2.5f, 0.10f }, 0.0f, -2.05f);
    NkMat4f porte     = PoserAuSol({ 0.90f, 2.00f, 0.02f }, -0.70f, -1.99f);
    NkMat4f pied1     = PoserAuSol({ 0.06f, 0.70f, 0.06f }, 0.03f, 0.33f);
    NkMat4f tasse     = PoserSurTable({ 0.10f, 0.12f, 0.10f }, 0.60f, 0.70f);
    (void)murFond; (void)porte; (void)pied1; (void)tasse;
}
