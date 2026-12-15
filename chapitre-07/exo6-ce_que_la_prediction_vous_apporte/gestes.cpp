#include "NKMath/NkQuat.h"
#include "NKMath/NkAngle.h"
#include <cmath>
#include <cstdio>

using namespace nkentseu;
using namespace nkentseu::math;

static const double kPi = 3.14159265358979323846;

double Lacet(double t, double amplitude, double duree) {
    if (t <= 0.0) return 0.0;
    if (t >= duree) return amplitude;
    return amplitude * 0.5 * (1.0 - std::cos(kPi * t / duree));
}

NkVec3f VitesseAngulaire(const NkQuatf& from, const NkQuatf& to, float32 dtSeconds) {
    if (dtSeconds <= 0.f) return NkVec3f(0.f, 0.f, 0.f);
    NkQuatf delta = (to * from.Conjugate()).Normalized();
    if (delta.w < 0.f) delta = NkQuatf(-delta.x, -delta.y, -delta.z, -delta.w);
    const float32 angleRad = delta.Angle().Rad();
    if (angleRad <= 1e-6f) return NkVec3f(0.f, 0.f, 0.f);
    return delta.Axis() * (angleRad / dtSeconds);
}

NkQuatf Extrapoler(const NkQuatf& orientation, const NkVec3f& vitesse, float32 dtSeconds) {
    const float32 speedRad = vitesse.Len();
    if (speedRad > 1e-6f) {
        const NkVec3f axis = vitesse * (1.f / speedRad);
        const NkQuatf delta(NkAngle::FromRad(speedRad * dtSeconds), axis);
        return (delta * orientation).Normalized();
    }
    return orientation;
}

int main() {
    const double period = 1.0 / 72.0;
    struct G { const char* nom; double amp; double dur; } gestes[3] = {
        { "slow (45 deg in 1200 ms)",      45.0,  1.200 },
        { "fast (90 deg in 400 ms)",       90.0,  0.400 },
        { "half-turn (180 deg in 250 ms)", 180.0, 0.250 }
    };
    for (const auto& g : gestes) {
        int n = (int)(g.dur / period);
        double sumWith = 0.0, sumWithout = 0.0;
        NkQuatf prev = NkQuatf::RotateY(NkAngle(0.f));
        for (int i = 1; i <= n; ++i) {
            double t = i * period;
            NkQuatf cur  = NkQuatf::RotateY(NkAngle((float)Lacet(t, g.amp, g.dur)));
            NkQuatf next = NkQuatf::RotateY(NkAngle((float)Lacet(t + period, g.amp, g.dur)));
            NkVec3f v = VitesseAngulaire(prev, cur, (float32)period);
            NkQuatf pred = Extrapoler(cur, v, (float32)period);
            sumWith    += (next * pred.Conjugate()).Normalized().Angle().Deg();
            sumWithout += (next * cur.Conjugate()).Normalized().Angle().Deg();
            prev = cur;
        }
        double a = sumWith / n, s = sumWithout / n;
        std::printf("%s : with %.3f deg, without %.3f deg, ratio %.2f\n", g.nom, a, s, s / a);
    }
    return 0;
}
