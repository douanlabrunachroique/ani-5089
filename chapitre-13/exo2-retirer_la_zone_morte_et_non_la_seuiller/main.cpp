#include <cstdlib>
#include <iostream>

int main() {
    long long zone = 0;
    long long maximum = 0;
    int n = 0;
    if (!(std::cin >> zone >> maximum >> n)) {
        return 0;
    }

    long long morts = 0;
    long long ecart = 0;

    for (int i = 0; i < n; ++i) {
        long long manche = 0;
        std::cin >> manche;

        long long absolue = std::llabs(manche);
        long long vSeuillee = 0;
        long long vRetiree = 0;

        if (absolue < zone) {
            ++morts;
        } else {
            long long sAbs = maximum * absolue / 1000;
            long long rAbs = (zone >= 1000) ? maximum : (maximum * (absolue - zone) / (1000 - zone));
            long long signe = (manche < 0) ? -1 : 1;
            vSeuillee = signe * sAbs;
            vRetiree = signe * rAbs;
        }

        ecart += std::llabs(vSeuillee - vRetiree);
        std::cout << vSeuillee << ' ' << vRetiree << '\n';
    }

    std::cout << "MORTS " << morts << '\n';
    std::cout << "ECART " << ecart << '\n';

    return 0;
}
