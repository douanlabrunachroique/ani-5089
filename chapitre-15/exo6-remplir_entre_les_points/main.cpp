#include <cstdlib>
#include <iostream>
#include <vector>

int main() {
    long long images = 0;
    int n = 0;
    if (!(std::cin >> images >> n)) {
        return 0;
    }

    std::vector<long long> pos(n);
    for (int i = 0; i < n; ++i) {
        std::cin >> pos[i];
    }

    long long saut = 0;
    for (int i = 1; i < n; ++i) {
        long long ecart = std::llabs(pos[i] - pos[i - 1]);
        if (ecart > saut) saut = ecart;
    }

    long long num_image = 0;
    if (n >= 2) {
        for (int s = 0; s < n - 1; ++s) {
            long long depart = pos[s];
            long long arrivee = pos[s + 1];
            for (long long i = 0; i < images; ++i) {
                long long fraction = i * 1000 / images;
                long long p = depart + (arrivee - depart) * i / images;
                std::cout << num_image << ' ' << fraction << ' ' << p << '\n';
                ++num_image;
            }
        }
        std::cout << num_image << " 1000 " << pos.back() << '\n';
        ++num_image;
    }

    std::cout << "IMAGES " << num_image << '\n';
    std::cout << "SAUT " << saut << '\n';
    return 0;
}
