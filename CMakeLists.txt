cmake_minimum_required(VERSION 3.28)
project(Doodle LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

include(FetchContent)

FetchContent_Declare(SFML
    GIT_REPOSITORY https://github.com/SFML/SFML.git
    GIT_TAG 3.1.0
    GIT_SHALLOW ON
    EXCLUDE_FROM_ALL
    SYSTEM)
set(SFML_BUILD_AUDIO OFF)
set(SFML_BUILD_NETWORK OFF)
FetchContent_MakeAvailable(SFML)

add_library(logika
    src/logika/Gracz.cpp
    src/logika/Platforma.cpp
    src/logika/Generator_platform.cpp
    src/logika/Kolizje.cpp
    src/logika/Swiat.cpp
    src/logika/Platforma_krucha.cpp
    src/logika/Platforma_sprezyna.cpp
    src/logika/Fabryka_platform.cpp
    src/logika/Zapis_gry.cpp)
target_include_directories(logika PUBLIC src/logika)

add_executable(doodle
    src/main.cpp
    src/sfml/Gra.cpp
    src/sfml/Rysowanie.cpp
    src/sfml/Obsluga_wejscia.cpp
    src/sfml/Interfejs.cpp)
target_include_directories(doodle PRIVATE src/sfml)
target_link_libraries(doodle PRIVATE SFML::Graphics logika)

target_compile_definitions(doodle PRIVATE
    "SCIEZKA_ASSETOW=\"${CMAKE_SOURCE_DIR}/assets/\""
    "SCIEZKA_ZAPISU=\"${CMAKE_BINARY_DIR}/zapis_gry.txt\"")

if(WIN32)
    add_custom_command(TARGET doodle POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E
                $<IF:$<BOOL:$<TARGET_RUNTIME_DLLS:doodle>>,copy_if_different,true>
                $<TARGET_RUNTIME_DLLS:doodle> $<TARGET_FILE_DIR:doodle>
        COMMAND_EXPAND_LISTS)
endif()
