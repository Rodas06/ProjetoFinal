cmake_minimum_required(VERSION 3.10)
project(NetworkSocketDemo)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Selecionar ficheiros e includes conforme o SO
if(WIN32)
    set(NETWORK_IMPL Windows/NetworkSocket.cpp)
    set(NETWORK_HEADERS Windows)
    set(NETWORK_LIBS ws2_32 iphlpapi)
else()
    set(NETWORK_IMPL Linux/NetworkSocket.cpp)
    set(NETWORK_HEADERS Linux)
    find_package(Threads REQUIRED)
endif()

# Include path - APENAS a pasta do SO atual
include_directories(${NETWORK_HEADERS})

# Executáveis
add_executable(servidor servidor.cpp ${NETWORK_IMPL})
add_executable(cliente cliente.cpp ${NETWORK_IMPL})

# Linking
target_link_libraries(servidor ${NETWORK_LIBS})
target_link_libraries(cliente ${NETWORK_LIBS})

if(NOT WIN32)
    target_link_libraries(servidor Threads::Threads)
    target_link_libraries(cliente Threads::Threads)
endif()