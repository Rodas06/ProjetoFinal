// NetworkSocket.h (versão Unix/Linux)
#pragma once
#include <string>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <unistd.h>

class NetworkSocket {
private:
    int socketHandle;
    int localPort;
    
    // Armazena endereço remoto para envios subsequentes
    sockaddr_in remoteAddr;
    bool remoteAddrSet;
    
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