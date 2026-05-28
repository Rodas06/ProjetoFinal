// NetworkSocket.h
#pragma once
#include <string>
#include <winsock2.h>
#include <ws2ipdef.h>
#include <iphlpapi.h>
#pragma comment(lib, "ws2_32.lib")
#pragma comment(lib, "iphlpapi.lib")

class NetworkSocket {
private:
    SOCKET socketHandle;
    int localPort;
    
    // Armazena endereço remoto para envios subsequentes
    sockaddr_in remoteAddr;
    bool remoteAddrSet;
    
    // Inicialização global do Winsock
    static bool winsockInitialized;
    static bool initializeWinsock();
    
public:
    // Construtor - cria socket servidor (listening num porto local)
    NetworkSocket(int port);
    
    // Destrutor
    ~NetworkSocket();
    
    // Define o endereço remoto para envios (cliente UDP)
    bool setRemoteAddress(const std::string& hostname, int remotePort);
    
    // Envia string para o endereço remoto
    bool send(const std::string& message);
    
    // Recebe string (bloqueia até haver dados)
    std::string receive(int maxLength = 1024);
    
    // Verifica se socket está válido
    bool isValid() const;
    
    // Retorna o porto local
    int getLocalPort() const { return localPort; }
};