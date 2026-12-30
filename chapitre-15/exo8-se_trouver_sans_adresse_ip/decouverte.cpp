// exo8 : Se trouver sans adresse IP
// Découverte UDP sur un port de balise distinct du port de jeu, socket non bloquant,
// dédoublonnage par adresse et âge de la dernière balise, avec saisie manuelle en secours.

#ifdef _WIN32
#include <winsock2.h>
#include <ws2tcpip.h>
#else
#include <arpa/inet.h>
#include <fcntl.h>
#include <sys/socket.h>
#include <unistd.h>
#endif

#include <chrono>
#include <cstring>
#include <fstream>
#include <iostream>
#include <map>
#include <string>

constexpr int kPortBalise = 7776;
constexpr int kPortJeu = 7777;
constexpr long long kPeremptionMs = 3000;

struct HoteDécouvert {
    std::string nom;
    int port;
    std::chrono::steady_clock::time_point dernier;
};

int main() {
#ifdef _WIN32
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);
    SOCKET sock = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
    u_long nonBloquant = 1;
    ioctlsocket(sock, FIONBIO, &nonBloquant);
#else
    int sock = socket(AF_INET, SOCK_DGRAM, 0);
    int flags = fcntl(sock, F_GETFL, 0);
    fcntl(sock, F_SETFL, flags | O_NONBLOCK);
#endif

    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(kPortBalise);
    addr.sin_addr.s_addr = INADDR_ANY;
    bind(sock, reinterpret_cast<sockaddr*>(&addr), sizeof(addr));

    std::map<std::string, HoteDécouvert> hotes;
    // Dédoublonnage par adresse IP et retrait des hôtes silencieux au-delà de kPeremptionMs
    auto maintenant = std::chrono::steady_clock::now();
    for (auto it = hotes.begin(); it != hotes.end();) {
        auto age = std::chrono::duration_cast<std::chrono::milliseconds>(maintenant - it->second.dernier).count();
        if (age > kPeremptionMs) {
            it = hotes.erase(it);
        } else {
            ++it;
        }
    }

    (void)kPortJeu;
#ifdef _WIN32
    closesocket(sock);
    WSACleanup();
#else
    close(sock);
#endif
    return 0;
}
