cmake_minimum_required(VERSION 3.20)
project(MaquetteFormation CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(NOT MSVC)
    add_compile_options(-Wall -Wextra)
endif()

# Bibliothèque : tout src/ sauf main.cpp (partagée par le programme et les tests).
# CONFIGURE_DEPENDS : CMake revoit la liste des .cpp à chaque build,
# donc les fichiers ajoutés par les autres sont pris en compte automatiquement.
file(GLOB LIB_SOURCES CONFIGURE_DEPENDS ${CMAKE_SOURCE_DIR}/src/*.cpp)
list(REMOVE_ITEM LIB_SOURCES ${CMAKE_SOURCE_DIR}/src/main.cpp)

add_library(maquette_lib STATIC ${LIB_SOURCES})
target_include_directories(maquette_lib PUBLIC ${CMAKE_SOURCE_DIR}/include)

# Chemin absolu du projet : data/ et output/ sont retrouvés quel que soit
# le dossier d'exécution (CLion exécute depuis cmake-build-debug/).
set(DEFINITION_PROJET "DOSSIER_PROJET=\"${CMAKE_SOURCE_DIR}\"")

# Programme principal
add_executable(maquette src/main.cpp)
target_link_libraries(maquette PRIVATE maquette_lib)
target_compile_definitions(maquette PRIVATE ${DEFINITION_PROJET})

# Tests unitaires (Doctest) : un seul exécutable "tests",
# un fichier xxx_test.cpp par classe, trouvé automatiquement.
enable_testing()

file(GLOB TEST_SOURCES CONFIGURE_DEPENDS ${CMAKE_SOURCE_DIR}/tests/*_test.cpp)

add_executable(tests ${CMAKE_SOURCE_DIR}/tests/test_main.cpp ${TEST_SOURCES})
target_link_libraries(tests PRIVATE maquette_lib)
target_include_directories(tests PRIVATE ${CMAKE_SOURCE_DIR}/tests)
target_compile_definitions(tests PRIVATE ${DEFINITION_PROJET})
add_test(NAME tests COMMAND tests)
