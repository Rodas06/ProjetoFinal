// NetworkSocket.cpp (versão Unix/Linux)
#include "NetworkSocket.h"
#include <iostream>
#include <cstring>
#include <sstream>
#include <cerrno>

// Construtor - servidor
NetworkSocket::NetworkSocket(int port)
    : socketHandle(-1), localPort(port), remoteAddrSet(false) {
    
    // Criar socket UDP (AF_INET = IPv4, SOCK_DGRAM = datagram/UDP)
    socketHandle = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
    
    if (socketHandle == -1) {
        std::cerr << "Erro: socket() falhou: " << strerror(errno) << std::endl;
        return;
    }
    
    // Preparar estrutura de endereço do servidor
    sockaddr_in serverAddr;
    memset(&serverAddr, 0, sizeof(serverAddr));
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_addr.s_addr = htonl(INADDR_ANY);  // Ouve em todas as interfaces
    serverAddr.sin_port = htons(port);
    
    // Fazer bind do socket ao porto local
    if (bind(socketHandle, (sockaddr*)&serverAddr, sizeof(serverAddr)) == -1) {
        std::cerr << "Erro: bind() falhou no porto " << port 
                  << ": " << strerror(errno) << std::endl;
        close(socketHandle);
        socketHandle = -1;
        return;
    }
    
    std::cout << "Socket criado e à escuta no porto " << port << std::endl;
}

// Destrutor
NetworkSocket::~NetworkSocket() {
    if (socketHandle != -1) {
        close(socketHandle);
    }
}

// Define endereço remoto para envios subsequentes
bool NetworkSocket::setRemoteAddress(const std::string& hostname, int remotePort) {
    if (socketHandle == -1) {
        std::cerr << "Erro: Socket inválido" << std::endl;
        return false;
    }
    
    // Resolver nome de host para endereço IP
    hostent* host = gethostbyname(hostname.c_str());
    
    if (host == nullptr) {
        std::cerr << "Erro: gethostbyname() falhou para '" << hostname 
                  << "': " << hstrerror(h_errno) << std::endl;
        return false;
    }
    
    // Preencher estrutura com endereço remoto
    memset(&remoteAddr, 0, sizeof(remoteAddr));
    remoteAddr.sin_family = AF_INET;
    remoteAddr.sin_port = htons(remotePort);
    
    // Copiar endereço IP resolvido
    memcpy(&remoteAddr.sin_addr, host->h_addr, host->h_length);
    
    remoteAddrSet = true;
    
    std::cout << "Endereço remoto definido: " << hostname << ":" << remotePort << std::endl;
    return true;
}

// Envia mensagem para endereço remoto
bool NetworkSocket::send(const std::string& message) {
    if (socketHandle == -1) {
        std::cerr << "Erro: Socket inválido" << std::endl;
        return false;
    }
    
    if (!remoteAddrSet) {
        std::cerr << "Erro: Endereço remoto não definido. "
                  << "Chame setRemoteAddress() primeiro" << std::endl;
        return false;
    }
    
    // Enviar dados (sendto para UDP)
    ssize_t bytesSent = sendto(socketHandle, 
                               message.c_str(), 
                               message.length(), 
                               0,
                               (sockaddr*)&remoteAddr, 
                               sizeof(remoteAddr));
    
    if (bytesSent == -1) {
        std::cerr << "Erro: sendto() falhou: " << strerror(errno) << std::endl;
        return false;
    }
    
    std::cout << "Enviados " << bytesSent << " bytes" << std::endl;
    return true;
}

// Recebe mensagem (bloqueia até haver dados)
std::string NetworkSocket::receive(int maxLength) {
    if (socketHandle == -1) {
        std::cerr << "Erro: Socket inválido" << std::endl;
        return "";
    }
    
    // Buffer para dados recebidos
    char* buffer = new char[maxLength];
    memset(buffer, 0, maxLength);
    
    // Estrutura para endereço do remetente
    sockaddr_in senderAddr;
    socklen_t senderAddrLen = sizeof(senderAddr);
    
    // Receber dados (recvfrom para UDP)
    ssize_t bytesReceived = recvfrom(socketHandle, 
                                      buffer, 
                                      maxLength - 1,  // Deixar espaço para null terminator
                                      0,
                                      (sockaddr*)&senderAddr, 
                                      &senderAddrLen);
    
    std::string result;
    
    if (bytesReceived == -1) {
        std::cerr << "Erro: recvfrom() falhou: " << strerror(errno) << std::endl;
    } else if (bytesReceived == 0) {
        std::cerr << "Aviso: Recebidos 0 bytes" << std::endl;
    } else {
        buffer[bytesReceived] = '\0';  // Null terminate a string
        result = std::string(buffer);
        
        // Mostrar informação do remetente
        char ipStr[INET_ADDRSTRLEN];
        inet_ntop(AF_INET, &senderAddr.sin_addr, ipStr, INET_ADDRSTRLEN);
        std::cout << "Recebidos " << bytesReceived << " bytes de " 
                  << ipStr << ":" << ntohs(senderAddr.sin_port) << std::endl;
    }
    
    delete[] buffer;
    return result;
}

// Verifica se socket está válido
bool NetworkSocket::isValid() const {
    return socketHandle != -1;
}