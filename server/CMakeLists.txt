cmake_minimum_required(VERSION 3.16)

project(server VERSION 1.0 LANGUAGES CXX)

# Fichiers sources du serveur
add_executable(server
    src/main.cpp
)

# Accès aux headers partagés (LPTF_Socket, etc.)
target_include_directories(server PRIVATE
    ${CMAKE_SOURCE_DIR}/shared
)

# Lien avec la bibliothèque partagée
target_link_libraries(server PRIVATE shared)

# Winsock2 sur Windows
if (WIN32)
    target_link_libraries(server PRIVATE ws2_32)
    target_link_libraries(server PRIVATE shared ws2_32 pthread)
endif()