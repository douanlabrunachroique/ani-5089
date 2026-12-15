#include "NKEvent/NkEventDispatcher.h"
#include "NKTime/NkChrono.h"
#include <cmath>
#include <cstdio>

using namespace nkentseu;

int main() {
    float yaw = 0.0f, pitch = 0.0f;
    const float sens = 0.002f; // rad par count
    NkChrono chrono;
    double nextPrint = 1000.0;
    long frames = 0;

    // Boucle de simulation fautive : lecture de NkInput.MouseRawDeltaX() sans vider
    while (chrono.Elapsed().ToMilliseconds() < 11000.0) {
        int rawX = NkInput.MouseRawDeltaX();
        int rawY = NkInput.MouseRawDeltaY();
        yaw   += rawX * sens;
        pitch += rawY * sens;
        ++frames;

        double ms = chrono.Elapsed().ToMilliseconds();
        if (ms >= nextPrint) {
            std::printf("t = %.1f s, frames = %ld, raw = %d, yaw = %.1f deg\n",
                        ms / 1000.0, frames, rawX, yaw * 180.0f / 3.14159265f);
            nextPrint += 1000.0;
        }
    }
    return 0;
}
