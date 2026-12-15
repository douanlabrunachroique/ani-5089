#include "NKMath/NkQuat.h"
#include "NKMath/NkAngle.h"
#include <cmath>
#include <cstdio>

using namespace nkentseu::math;

static NkVec3f Droite(const NkQuatf& q) {
    return q * NkVec3f(1.f, 0.f, 0.f);
}

int main() {
    const NkVec3f tetePos{ 0.30f, 1.70f, 1.20f };
    const float demiEcart = 0.063f * 0.5f; // 0.0315 m
    const NkVec3f axeMonde{ 1.f, 0.f, 0.f };

    struct Cas { const char* nom; NkQuatf q; } cas[3] = {
        { "neutral", NkQuatf::Identity() },
        { "roll 30", NkQuatf::RotateZ(NkAngle(30.f)) },
        { "yaw 90",  NkQuatf::RotateY(NkAngle(90.f)) }
    };

    for (const auto& c : cas) {
        NkVec3f d = Droite(c.q);
        NkVec3f gTete = tetePos - d * demiEcart;
        NkVec3f dTete = tetePos + d * demiEcart;
        NkVec3f gMonde = tetePos - axeMonde * demiEcart;
        NkVec3f dMonde = tetePos + axeMonde * demiEcart;

        std::printf("%s, head : L (%.4f, %.4f, %.4f) R (%.4f, %.4f, %.4f)\n",
                    c.nom, gTete.x, gTete.y, gTete.z, dTete.x, dTete.y, dTete.z);
        std::printf("%s, world : L (%.4f, %.4f, %.4f) R (%.4f, %.4f, %.4f)\n",
                    c.nom, gMonde.x, gMonde.y, gMonde.z, dMonde.x, dMonde.y, dMonde.z);

        float dx = gTete.x - gMonde.x, dy = gTete.y - gMonde.y, dz = gTete.z - gMonde.z;
        float ecartMm = std::sqrt(dx * dx + dy * dy + dz * dz) * 1000.f;
        std::printf("%s : gap %.2f mm\n", c.nom, ecartMm);
    }
    return 0;
}
