# cmake_minimum_required(VERSION 3.16)

# project(client VERSION 1.0 LANGUAGES CXX)

# # Fichiers sources du client
# add_executable(client
#     src/main.cpp
#     src/LPTF_Client/LPTF_Client.cpp
# )

# # Accès aux headers partagés (LPTF_Socket, etc.)
# target_include_directories(client PRIVATE
#     ${CMAKE_SOURCE_DIR}/shared
# )

# # Lien avec la bibliothèque partagée
# target_link_libraries(client PRIVATE shared)

# # Winsock2 sur Windows
# if (WIN32)
#     target_link_libraries(client PRIVATE ws2_32)
# endif()

cmake_minimum_required(VERSION 3.16)
project(client VERSION 1.0 LANGUAGES CXX)

set(CLIENT_SOURCES
    src/main.cpp
    src/LPTF_Client/LPTF_Client.cpp
)

if (WIN32)
    list(APPEND CLIENT_SOURCES
        src/LPTF_Client/LPTF_Client_Windows.cpp
    )
else()
    list(APPEND CLIENT_SOURCES
        src/LPTF_Client/LPTF_Client_Linux.cpp
    )
endif()

add_executable(client ${CLIENT_SOURCES})

target_include_directories(client PRIVATE
    ${CMAKE_SOURCE_DIR}/shared
    ${CMAKE_CURRENT_SOURCE_DIR}/src
)

target_link_libraries(client PRIVATE shared)


if (WIN32)
    target_link_libraries(client PRIVATE ws2_32)
else()
    target_link_libraries(client PRIVATE pthread)
endif()

if (WIN32)
    target_link_options(client PRIVATE
        -static
        -static-libgcc
        -static-libstdc++
    )
endif()