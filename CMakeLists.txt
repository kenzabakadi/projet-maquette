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

# Tests unitaires
enable_testing()

set(TESTS test_heures test_ue test_maquette test_fichier)
foreach(nom_test ${TESTS})
    add_executable(${nom_test} tests/${nom_test}.cpp)
    target_link_libraries(${nom_test} PRIVATE maquette_lib)
    target_include_directories(${nom_test} PRIVATE ${CMAKE_SOURCE_DIR}/tests)
    target_compile_definitions(${nom_test} PRIVATE ${DEFINITION_PROJET})
    add_test(NAME ${nom_test} COMMAND ${nom_test})
endforeach()

# Cible "run_tests" : compile puis exécute tous les tests
add_custom_target(run_tests
        COMMAND ${CMAKE_CTEST_COMMAND} --output-on-failure
        DEPENDS ${TESTS})