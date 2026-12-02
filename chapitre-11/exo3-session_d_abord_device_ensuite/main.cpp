#include <iostream>
#include <string>

int main() {
    int n = 0;
    if (!(std::cin >> n)) {
        return 0;
    }

    bool sessionExists = false;
    bool requirementsRequested = false;
    bool deviceExists = false;
    bool deviceComplete = false;

    int fautes = 0;
    int repli = 0;

    for (int i = 1; i <= n; ++i) {
        std::string geste;
        std::cin >> geste;

        std::string verdict = "OK";
        if (geste == "SESSION") {
            if (sessionExists) {
                verdict = "DEJA CREEE";
            } else {
                sessionExists = true;
            }
        } else if (geste == "EXIGENCES") {
            if (!sessionExists) {
                verdict = "PAS DE SESSION";
            } else {
                requirementsRequested = true;
            }
        } else if (geste == "DEVICE") {
            if (deviceExists) {
                verdict = "DEJA CREE";
            } else if (!sessionExists) {
                verdict = "SANS SESSION";
            } else if (!requirementsRequested) {
                deviceExists = true;
                deviceComplete = false;
                verdict = "EXIGENCES IGNOREES";
            } else {
                deviceExists = true;
                deviceComplete = true;
            }
        } else if (geste == "LIER") {
            if (!deviceExists) {
                verdict = "PAS DE DEVICE";
            } else if (!deviceComplete) {
                verdict = "LIAISON ECHOUE";
                repli = 1;
            }
        }

        if (verdict != "OK") {
            ++fautes;
        }

        std::cout << i << ' ' << geste << ' ' << verdict << '\n';
    }

    std::cout << "FAUTES " << fautes << '\n';
    std::cout << "REPLI " << repli << '\n';

    return 0;
}
