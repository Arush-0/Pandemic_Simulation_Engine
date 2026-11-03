cmake_minimum_required(VERSION 3.16)

project(PandemicSimulation)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Include header files.
include_directories(include)

# Simulation library.
add_library(simulation
    src/Grid.cpp
    src/Random.cpp
    src/Simulation.cpp
    src/CSVWriter.cpp
    src/CLI.cpp
    src/ThreadPool.cpp
    src/SnapshotWriter.cpp
    src/ParameterSweep.cpp
)
add_executable(pandemic_sim
    src/main.cpp
)

target_link_libraries(pandemic_sim simulation)

# Basic test executable.
add_executable(simulation_tests
    tests/test.cpp
)

target_link_libraries(simulation_tests simulation)

# Enable testing.
enable_testing()

add_test(NAME BasicSimulationTests COMMAND simulation_tests)

# Part D: Performance benchmark
add_executable(performance_benchmark src/benchmark.cpp)
target_link_libraries(performance_benchmark simulation)
