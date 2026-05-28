// servidor.cpp
#include "NetworkSocket.h"
#include <iostream>

int main() {
    NetworkSocket server(5000);
    
    if (!server.isValid()) {
        std::cerr << "Falha ao criar socket servidor" << std::endl;
        return 1;
    }
    
    std::cout << "Servidor à escuta. À espera de mensagens..." << std::endl;
    
    while (true) {
        std::string msg = server.receive();
        if (!msg.empty()) {
            std::cout << "Servidor recebeu: " << msg << std::endl;
        }
    }
    
    return 0;
}