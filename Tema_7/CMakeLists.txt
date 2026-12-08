cmake_minimum_required(VERSION 3.10)

project(paoo_fleet_demo
    VERSION 1.0
    DESCRIPTION "Aplicatie demonstrativa PAOO"
    LANGUAGES CXX
)

# Configurare standard C++17 obligatoriu, fara extensii de compilator (Lab 2)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Punem executabilul final direct in folderul build/
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR})

# Includem subdirectorul src/ care contine propriul CMakeLists.txt
add_subdirectory(src)