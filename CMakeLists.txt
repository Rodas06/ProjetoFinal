cmake_minimum_required(VERSION 3.20)
project(Projeto)

set(CMAKE_CXX_STANDARD 20)

# Adicionados todos os ficheiros de implementação (.cpp) necessários
add_executable(Projeto 
    main.cpp 
    User.cpp 
    Msg.cpp 
    NetworkSocket.cpp
)