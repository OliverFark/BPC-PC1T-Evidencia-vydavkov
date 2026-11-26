cmake_minimum_required(VERSION 3.10)

project(EvidenciaVydavkov LANGUAGES C)

# Jazykovy standard C90
set(CMAKE_C_STANDARD 90)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

# Vysledny program a jeho zdrojove subory
add_executable(EvidenciaVydavkov
    main.c
    Function.c
)

# Hlavickove subory (Function.h) hlada v priecinku projektu
target_include_directories(EvidenciaVydavkov PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
)

# Skopiruje vydavky.txt vedla spusteneho programu, aby ho program nasiel
configure_file(
    "${CMAKE_CURRENT_SOURCE_DIR}/vydavky.txt"
    "${CMAKE_CURRENT_BINARY_DIR}/vydavky.txt"
    COPYONLY
)