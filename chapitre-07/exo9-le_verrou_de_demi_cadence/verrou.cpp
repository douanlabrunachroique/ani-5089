#include "NKTime/NkChrono.h"
#include <cmath>
#include <cstdio>

using namespace nkentseu;

void AttendreDemiCadence(uint64_t frameStartNs, double twoPeriodsMs) {
    double elapsedMs = (double)(NkChrono::Now().nanoseconds - frameStartNs) * 1e-6;
    if (elapsedMs < twoPeriodsMs) {
        NkChrono::SleepMilliseconds((uint32_t)(twoPeriodsMs - elapsedMs));
    }
}
