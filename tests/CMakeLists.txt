cmake_minimum_required(VERSION 3.16)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# ── Google Test ───────────────────────────────────────────────────────────────
find_package(GTest REQUIRED)

# ── Qt Test ───────────────────────────────────────────────────────────────────
find_package(Qt6 REQUIRED COMPONENTS Widgets Test)
set(CMAKE_AUTOMOC ON)

# ── Tests for LPTF_Packet ─────────────────────────────────────────────────────────
add_executable(test_packet
    test_packet.cpp
)


target_include_directories(test_packet PRIVATE
    ${CMAKE_SOURCE_DIR}/shared
    ${CMAKE_SOURCE_DIR}/server/src
    "C:/Program Files/msys64/mingw64/include"
)

target_link_libraries(test_packet PRIVATE
    shared
    GTest::GTest
    GTest::Main
)

if (WIN32)
    target_link_libraries(test_packet PRIVATE ws2_32)
endif()

# ── Tests for LPTF_Database ───────────────────────────────────────────────────────
find_library(PQXX_LIB pqxx
    PATHS "C:/Program Files/msys64/mingw64/lib"
    REQUIRED
)
find_library(PQ_LIB pq
    PATHS "C:/Program Files/msys64/mingw64/lib"
    REQUIRED
)

add_executable(test_database
    test_database.cpp
    ${CMAKE_SOURCE_DIR}/server/src/LPTF_Database/LPTF_Database.cpp
)

set_source_files_properties(
    test_database.cpp
    PROPERTIES
    COMPILE_FLAGS "-Wno-error -Wno-deprecated-declarations"
)

target_include_directories(test_database PRIVATE
    ${CMAKE_SOURCE_DIR}/shared
    ${CMAKE_SOURCE_DIR}/server/src
    "C:/Program Files/msys64/mingw64/include"
)

target_link_libraries(test_database PRIVATE
    shared
    GTest::GTest
    GTest::Main
    ${PQXX_LIB}
    ${PQ_LIB}
)

if (WIN32)
    target_link_libraries(test_database PRIVATE ws2_32)
endif()

# ── Tests for LPTF_Client ─────────────────────────────────────────────────────────
add_executable(test_client
    test_client.cpp
)

target_include_directories(test_client PRIVATE
    ${CMAKE_SOURCE_DIR}/shared
    ${CMAKE_SOURCE_DIR}/client/src
    "C:/Program Files/msys64/mingw64/include"
)

target_link_libraries(test_client PRIVATE
    shared
    GTest::GTest
    GTest::Main
)

if (WIN32)
    target_link_libraries(test_client PRIVATE ws2_32)
endif()

# ── Tests for GUI (Qt Test) ───────────────────────────────────────────────────────
add_executable(test_gui
    test_gui.cpp
    ${CMAKE_SOURCE_DIR}/server/src/gui/MainWindow.cpp
    ${CMAKE_SOURCE_DIR}/server/src/gui/StartDialog.cpp
    ${CMAKE_SOURCE_DIR}/server/src/LPTF_Database/LPTF_Database.cpp
    ${CMAKE_SOURCE_DIR}/server/src/gui/AnalysisDialog.cpp
    ${CMAKE_SOURCE_DIR}/server/src/LPTF_Analysis/LPTF_Analysis.cpp
)

set_source_files_properties(
    ${CMAKE_SOURCE_DIR}/server/src/LPTF_Database/LPTF_Database.cpp
    PROPERTIES
    COMPILE_FLAGS "-Wno-error -Wno-deprecated-declarations"
)

target_include_directories(test_gui PRIVATE
    ${CMAKE_SOURCE_DIR}/shared
    ${CMAKE_SOURCE_DIR}/server/src
    "C:/Program Files/msys64/mingw64/include"
)

target_link_libraries(test_gui PRIVATE
    shared
    Qt6::Widgets
    Qt6::Test
    ${PQXX_LIB}
    ${PQ_LIB}
)

if (WIN32)
    target_link_libraries(test_gui PRIVATE ws2_32)
endif()

target_compile_options(test_packet PRIVATE -finput-charset=UTF-8 -fexec-charset=UTF-8)
target_compile_options(test_database PRIVATE -finput-charset=UTF-8 -fexec-charset=UTF-8)
target_compile_options(test_gui PRIVATE -finput-charset=UTF-8 -fexec-charset=UTF-8)

# ── Tests registration in CTest ─────────────────────────────────────────────────
include(GoogleTest)
gtest_discover_tests(test_packet)
gtest_discover_tests(test_database)
gtest_discover_tests(test_client)