# Biblioteca statica ce grupeaza implementarea ierarhiei de clase si utilitarele
add_library(fleet_lib STATIC
    Vehicle.cpp
    Car.cpp
    Truck.cpp
    Diagnostics.cpp
)

# Expunem directorul inc/ (PUBLIC => mostenit automat de target-urile care leaga fleet_lib)
# Headerele se includ sub forma <fleet/Car.hpp> (conform Lab 2)
target_include_directories(fleet_lib PUBLIC
    ${PROJECT_SOURCE_DIR}/inc
)

# Warning-uri stricte la compilare (prind erori subtile precum ordinea de initializare)
target_compile_options(fleet_lib PRIVATE
    $<$<CXX_COMPILER_ID:GNU,Clang>:-Wall -Wextra -Wpedantic>
    $<$<CXX_COMPILER_ID:MSVC>:/W4>
)

# Executabilul principal al aplicatiei demonstrative
add_executable(${PROJECT_NAME}
    main.cpp
)

# Legam executabilul de biblioteca fleet_lib
target_link_libraries(${PROJECT_NAME} PRIVATE
    fleet_lib
)

target_compile_options(${PROJECT_NAME} PRIVATE
    $<$<CXX_COMPILER_ID:GNU,Clang>:-Wall -Wextra -Wpedantic>
    $<$<CXX_COMPILER_ID:MSVC>:/W4>
)