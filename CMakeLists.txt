cmake_minimum_required(VERSION 3.16)

project(9-cercles VERSION 1.0 LANGUAGES CXX)

# Standard C++17 obligatoire
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Flags de compilation stricts (warnings traités comme erreurs)
if (MSVC)
    add_compile_options(/W4 /WX)
else()
    add_compile_options(-Wall -Wextra -Werror)
endif()

# Dossier des headers partagés (LPTF_Socket, LPTF_Packet, etc.)
include_directories(${CMAKE_SOURCE_DIR}/shared)

# Sous-projets
add_subdirectory(shared)
add_subdirectory(client)
add_subdirectory(server)

enable_testing()
add_subdirectory(tests)