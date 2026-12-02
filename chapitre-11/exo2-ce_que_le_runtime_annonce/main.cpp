#include <iostream>
#include <string>
#include <unordered_set>

int main() {
    int e = 0;
    if (!(std::cin >> e)) {
        return 0;
    }

    std::unordered_set<std::string> offertes;
    for (int i = 0; i < e; ++i) {
        std::string ext;
        std::cin >> ext;
        offertes.insert(ext);
    }

    int f = 0;
    if (!(std::cin >> f)) {
        return 0;
    }

    int renoncees = 0;
    for (int i = 0; i < f; ++i) {
        std::string fonction;
        std::string extension;
        std::cin >> fonction >> extension;

        if (offertes.find(extension) != offertes.end()) {
            std::cout << fonction << " DISPONIBLE\n";
        } else {
            std::cout << fonction << " RENONCEE\n";
            ++renoncees;
        }
    }

    std::cout << "OFFERTES " << e << '\n';
    std::cout << "RENONCEES " << renoncees << '\n';

    return 0;
}
