# Bibliothèque partagée entre client et serveur
# On ajoute les sources au fur et à mesure des cercles

# Cercle 1 — LPTF_Socket
add_library(shared STATIC
    LPTF_Socket/LPTF_Socket.cpp
    LPTF_Packet/LPTF_Packet.cpp
)

target_include_directories(shared PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
)

# Winsock2 sur Windows
if (WIN32)
    target_link_libraries(shared PUBLIC ws2_32)
endif()