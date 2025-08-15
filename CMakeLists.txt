cmake_minimum_required(VERSION 3.23)
project(DatalinkSimulator)

set(CMAKE_CXX_STANDARD 17)

add_executable(DatalinkSimulator
        main.cpp
        AircraftData.cpp
        CombatEngine.cpp
        DatalinkSystem.cpp
        GroundData.cpp
        Logger.cpp
        GridVisualizer.cpp
        AsciiArtDatabase.cpp
)

