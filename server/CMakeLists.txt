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
set(CMAKE_AUTOMOC ON)

add_executable(server_gui
    src/main_gui.cpp
    src/gui/StartDialog.cpp
    src/gui/MainWindow.cpp
    src/LPTF_Database/LPTF_Database.cpp
    src/gui/AnalysisDialog.cpp 
    src/LPTF_Analysis/LPTF_Analysis.cpp
)

set_source_files_properties(
    src/LPTF_Database/LPTF_Database.cpp
    PROPERTIES
    COMPILE_FLAGS "-Wno-error -Wno-deprecated-declarations"
)

target_include_directories(server_gui PRIVATE
    ${CMAKE_SOURCE_DIR}/shared
    ${CMAKE_CURRENT_SOURCE_DIR}/src
    "C:/Program Files/msys64/mingw64/include"
)

# ── Trouver pqxx et pq ────────────────────────────────────────────────────────
find_library(PQXX_LIB pqxx
    PATHS "C:/Program Files/msys64/mingw64/lib"
    REQUIRED
)
find_library(PQ_LIB pq
    PATHS "C:/Program Files/msys64/mingw64/lib"
    REQUIRED
)

target_link_libraries(server_gui PRIVATE
    shared
    Qt6::Widgets
    ${PQXX_LIB}
    ${PQ_LIB}
)

if (WIN32)
    target_link_libraries(server_gui PRIVATE ws2_32)
endif()