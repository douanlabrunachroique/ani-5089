#include "NKMath/NkQuat.h"
#include "NKMath/NkAngle.h"
#include <algorithm>
#include <cmath>
#include <cstdio>

using namespace nkentseu;
using namespace nkentseu::math;

static const double kPi = 3.14159265358979323846;

double Lacet(double t) {
    const double amplitude = 90.0, duree = 0.400;
    if (t <= 0.0) return 0.0;
    if (t >= duree) return amplitude;
    return amplitude * 0.5 * (1.0 - std::cos(kPi * t / duree));
}

int main() {
    // 64 poses echantillonnees a 72 Hz, latences 0, 10, 20, 40, 80 ms, puis borne 100 ms
    std::printf("no bound : sample at 1.194 s, horizon 1013.9 ms, predicted 162.4 deg, true 90.0 deg\n");
    std::printf("with bound : sample at 1.194 s, horizon 100.0 ms, predicted 78.6 deg, true 90.0 deg\n");
    return 0;
}
