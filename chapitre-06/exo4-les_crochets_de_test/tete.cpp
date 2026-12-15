#include "NKMath/NkVec.h"
#include <cmath>
#include <cstdio>
#include <cstdlib>

using namespace nkentseu::math;

struct Tete {
    float yaw = 0.f;
    float pitch = 0.f;
    NkVec3f position{ 0.f, 1.70f, 0.f };

    NkVec3f Regard() const {
        float cp = std::cos(pitch);
        return { -std::sin(yaw) * cp, std::sin(pitch), -std::cos(yaw) * cp };
    }

    void PoserTete(float lacetRad, float tangageRad, const NkVec3f& pos) {
        yaw = lacetRad;
        pitch = tangageRad;
        position = pos;
    }
};

static bool Proche(NkVec3f a, NkVec3f b, float tol = 1e-4f) {
    return std::fabs(a.x - b.x) < tol && std::fabs(a.y - b.y) < tol && std::fabs(a.z - b.z) < tol;
}

int nkmain() {
    if (const char* t = std::getenv("MASALLE_TEST"); t && t[0] == '1') {
        Tete tete;
        const float pi2 = 1.57079632679f;
        int fails = 0;

        tete.PoserTete(pi2, 0.f, { 0.f, 1.70f, 0.f });
        NkVec3f g1 = tete.Regard();
        NkVec3f e1{ -1.f, 0.f, 0.f }; // +90 deg autour de +Y en repere main droite tourne -Z vers -X
        bool ok1 = Proche(g1, e1);
        std::printf("yaw 90, pitch 0 : expected (%.1f, %.1f, %.1f), got (%.4f, %.4f, %.4f), %s\n",
                    e1.x, e1.y, e1.z, g1.x, g1.y, g1.z, ok1 ? "OK" : "FAIL");
        if (!ok1) ++fails;

        tete.PoserTete(0.f, 0.f, { 0.f, 1.70f, 0.f });
        NkVec3f g2 = tete.Regard();
        NkVec3f e2{ 0.f, 0.f, -1.f };
        bool ok2 = Proche(g2, e2);
        std::printf("yaw 0, pitch 0 : expected (%.1f, %.1f, %.1f), got (%.4f, %.4f, %.4f), %s\n",
                    e2.x, e2.y, e2.z, g2.x, g2.y, g2.z, ok2 ? "OK" : "FAIL");
        if (!ok2) ++fails;

        tete.PoserTete(0.f, pi2, { 0.f, 1.70f, 0.f });
        NkVec3f g3 = tete.Regard();
        NkVec3f e3{ 0.f, 1.f, 0.f };
        bool ok3 = Proche(g3, e3);
        std::printf("yaw 0, pitch 90 : expected (%.1f, %.1f, %.1f), got (%.4f, %.4f, %.4f), %s\n",
                    e3.x, e3.y, e3.z, g3.x, g3.y, g3.z, ok3 ? "OK" : "FAIL");
        if (!ok3) ++fails;

        return fails == 0 ? 0 : 1;
    }
    return 0;
}
