#ifndef MANCHE_H
#define MANCHE_H

#include <cmath>

inline float VitesseSeuillee(float manche, float zoneMorte, float vitesseMax) {
    float absolue = std::fabs(manche);
    if (absolue < zoneMorte) {
        return 0.0f;
    }
    float signe = (manche < 0.0f) ? -1.0f : 1.0f;
    return signe * vitesseMax * absolue;
}

inline float VitesseRetiree(float manche, float zoneMorte, float vitesseMax) {
    float absolue = std::fabs(manche);
    if (absolue < zoneMorte) {
        return 0.0f;
    }
    float signe = (manche < 0.0f) ? -1.0f : 1.0f;
    if (zoneMorte >= 1.0f) {
        return signe * vitesseMax;
    }
    float normalisee = (absolue - zoneMorte) / (1.0f - zoneMorte);
    return signe * vitesseMax * normalisee;
}

#endif
