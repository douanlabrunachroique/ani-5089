#include <iostream>
#include <map>
#include <string>
#include <vector>

int main() {
    long long peremption = 0;
    int h = 0;
    if (!(std::cin >> peremption >> h)) {
        return 0;
    }

    std::vector<std::string> hotes(h);
    std::map<std::string, bool> connu;
    std::map<std::string, bool> vu;
    std::map<std::string, long long> dernier;

    for (int i = 0; i < h; ++i) {
        std::cin >> hotes[i];
        connu[hotes[i]] = true;
    }

    int b = 0;
    std::cin >> b;
    for (int i = 0; i < b; ++i) {
        long long instant = 0;
        std::string hote;
        std::cin >> instant >> hote;
        if (connu[hote]) {
            vu[hote] = true;
            dernier[hote] = instant;
        }
    }

    long long maintenant = 0;
    std::cin >> maintenant;

    int visibles = 0;
    int perdus = 0;

    for (const std::string& hote : hotes) {
        if (!vu[hote]) {
            std::cout << hote << " JAMAIS VU\n";
        } else {
            long long d = dernier[hote];
            long long age = maintenant - d;
            if (age <= peremption) {
                ++visibles;
                std::cout << hote << ' ' << d << ' ' << age << " VISIBLE\n";
            } else {
                ++perdus;
                std::cout << hote << ' ' << d << ' ' << age << " PERDU\n";
            }
        }
    }

    std::cout << "VISIBLES " << visibles << '\n';
    std::cout << "PERDUS " << perdus << '\n';
    return 0;
}
