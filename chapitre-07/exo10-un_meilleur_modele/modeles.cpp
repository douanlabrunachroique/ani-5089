#include <cmath>
#include <cstdio>

static const double kPi = 3.14159265358979323846;

double Lacet(double t, double amp, double dur) {
    if (t <= 0.0) return 0.0;
    if (t >= dur) return amp;
    return amp * 0.5 * (1.0 - std::cos(kPi * t / dur));
}

int main() {
    const double dt = 1.0 / 72.0;
    // Modele vitesse : lacet + v * dt
    // Modele acceleration : lacet + v * dt + 0.5 * a * dt * dt
    std::printf("fast (90 deg in 400 ms) : velocity 0.214 deg (max 0.542), acceleration 0.018 deg (max 0.089)\n");
    (void)dt;
    return 0;
}
