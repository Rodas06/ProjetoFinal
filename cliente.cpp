// cliente.cpp
#include "NetworkSocket.h"
#include <iostream>
#include <thread>
#include <chrono>

int main() {
    NetworkSocket client(0);  // Porta 0 = SO escolhe uma porta livre
    
    if (!client.isValid()) {
        std::cerr << "Falha ao criar socket cliente" << std::endl;
        return 1;
    }
    
    if (!client.setRemoteAddress("127.0.0.1", 5000)) {
        std::cerr << "Falha ao definir endereço remoto" << std::endl;
        return 1;
    }
    
    for (int i = 0; i < 5; ++i) {
        std::string msg = "Mensagem " + std::to_string(i + 1);
        if (client.send(msg)) {
            std::cout << "Cliente enviou: " << msg << std::endl;
        }
        std::this_thread::sleep_for(std::chrono::seconds(1));
    }
    
    return 0;
}