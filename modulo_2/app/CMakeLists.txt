cmake_minimum_required(VERSION 3.16)
project(GDMLSmokeTest LANGUAGES CXX)

find_package(Geant4 REQUIRED gdml)
include(${Geant4_USE_FILE})

add_executable(gdml-smoke main.cc)
target_link_libraries(gdml-smoke ${Geant4_LIBRARIES})
