#include <iostream>
#include <string>

static long long RacineEntiere(long long n) {
    if (n <= 0) {
        return 0;
    }
    long long lo = 0;
    long long hi = 3000000000LL;
    if (hi > n) {
        hi = n;
    }
    while (lo < hi) {
        long long mid = lo + (hi - lo + 1) / 2;
        if (mid <= n / mid) {
            lo = mid;
        } else {
            hi = mid - 1;
        }
    }
    return lo;
}

int main() {
    int n = 0;
    if (!(std::cin >> n)) {
        return 0;
    }

    long long verticaux = 0;
    long long utilisables = 0;

    for (int i = 0; i < n; ++i) {
        std::string nom;
        long long x = 0;
        long long y = 0;
        long long z = 0;
        std::cin >> nom >> x >> y >> z;
        (void)y;

        long long longueur = RacineEntiere(x * x + z * z);
        if (longueur <= 100) {
            ++verticaux;
            std::cout << nom << " REGARD VERTICAL\n";
        } else {
            long long ax = x * 1000 / longueur;
            long long az = z * 1000 / longueur;
            long long dx = -az;
            long long dz = ax;
            ++utilisables;
            std::cout << nom << ' ' << ax << ' ' << az << ' ' << dx << ' ' << dz << '\n';
        }
    }

    std::cout << "VERTICAUX " << verticaux << '\n';
    std::cout << "UTILISABLES " << utilisables << '\n';

    return 0;
}
