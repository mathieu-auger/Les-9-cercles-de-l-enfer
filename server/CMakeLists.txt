cmake_minimum_required(VERSION 3.16)
project(server VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# ── Version console (existante, inchangée) ───────────────────────────────────
add_executable(server
    src/main.cpp
)

target_include_directories(server PRIVATE
    ${CMAKE_SOURCE_DIR}/shared
)

target_link_libraries(server PRIVATE shared)

if (WIN32)
    target_link_libraries(server PRIVATE ws2_32)
    target_link_libraries(server PRIVATE shared ws2_32 pthread)
endif()

# ── Version GUI (nouvelle) ────────────────────────────────────────────────────
find_package(Qt6 REQUIRED COMPONENTS Widgets)

# Qt6 exige que les fichiers avec Q_OBJECT soient traités par MOC
# cmake le fait automatiquement avec AUTOMOC
set(CMAKE_AUTOMOC ON)

add_executable(server_gui
    src/main_gui.cpp
    src/gui/StartDialog.cpp
    src/gui/MainWindow.cpp
)

target_include_directories(server_gui PRIVATE
    ${CMAKE_SOURCE_DIR}/shared
    ${CMAKE_CURRENT_SOURCE_DIR}/src
)

target_link_libraries(server_gui PRIVATE
    shared
    Qt6::Widgets
)

if (WIN32)
    target_link_libraries(server_gui PRIVATE ws2_32)
endif()