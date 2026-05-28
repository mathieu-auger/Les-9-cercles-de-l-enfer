cmake_minimum_required(VERSION 3.16)

project(client VERSION 1.0 LANGUAGES CXX)

# Fichiers sources du client
add_executable(client
    src/main.cpp
    src/LPTF_Client/LPTF_Client.cpp
)

# Accès aux headers partagés (LPTF_Socket, etc.)
target_include_directories(client PRIVATE
    ${CMAKE_SOURCE_DIR}/shared
)

# Lien avec la bibliothèque partagée
target_link_libraries(client PRIVATE shared)

# Winsock2 sur Windows
if (WIN32)
    target_link_libraries(client PRIVATE ws2_32)
endif()