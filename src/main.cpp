#include "User.h"
#include <iostream>
#include <string>
#include <thread>
#include <atomic>
#include <mutex>
using namespace std;
atomic<bool> running(true);
mutex coutMutex;

void receiveLoop(User& user, const std::string& peerName, const std::string& myName) {
    while (running) {
        try {
            std::string msg = user.receiveMessage();

            std::lock_guard<std::mutex> lock(coutMutex);
            // Effacer la ligne en cours (le prompt "[Moi] : ")
            std::cout << "\r\033[K";
            // Afficher le message reçu
            std::cout << "[" << peerName << "] : " << msg << std::endl;
            // Réafficher le prompt
            std::cout << "[" << myName << "] : " << std::flush;

        } catch (...) {
            running = false;
            break;
        }
    }
}

void sendLoop(User& user, const std::string& myName) {
    std::string line;
    while (running) {
        {
            std::lock_guard<std::mutex> lock(coutMutex);
            std::cout << "[" << myName << "] : " << std::flush;
        }

        if (!std::getline(std::cin, line)) break;
        if (!running) break;
        if (line.empty()) continue;

        try {
            user.sendMessage(line);
            // Confirmer l'envoi
            std::lock_guard<std::mutex> lock(coutMutex);
            std::cout << "\033[1A\r\033[K";
            std::cout << "[" << myName << "] : " << line << std::endl;
        } catch (...) {
            running = false;
            break;
        }
    }
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cout << "Usage:" << std::endl;
        std::cout << "  Ecouter  : messenger.exe --listen 9090" << std::endl;
        std::cout << "  Connecter: messenger.exe --connect 127.0.0.1 9090" << std::endl;
        return 1;
    }

    std::string mode = argv[1];

    try {
        if (mode == "--listen") {
            int port = std::stoi(argv[2]);
            User salah("Salah", "0.0.0.0", port);
            salah.listen();

            std::cout << "\n=== Canal securise etabli ! ===" << std::endl;
            std::cout << "Tape tes messages (Ctrl+C pour quitter)\n" << std::endl;

            std::thread receiver(receiveLoop, std::ref(salah), "Ahmed", "Salah");
            sendLoop(salah, "Salah");
            receiver.join();

        } else if (mode == "--connect") {
            std::string address = argv[2];
            int port = std::stoi(argv[3]);
            User ahmed("Ahmed", address, port);
            ahmed.connect();

            std::cout << "\n=== Canal securise etabli ! ===" << std::endl;
            std::cout << "Tape tes messages (Ctrl+C pour quitter)\n" << std::endl;

            std::thread receiver(receiveLoop, std::ref(ahmed), "Salah", "Ahmed");
            sendLoop(ahmed, "Ahmed");
            receiver.join();

        } else {
            std::cerr << "Mode inconnu : " << mode << std::endl;
            return 1;
        }

    } catch (const std::exception& e) {
        std::cerr << "Erreur : " << e.what() << std::endl;
        return 1;
    }

    return 0;
}