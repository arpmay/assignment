cmake_minimum_required(VERSION 3.16)

project(DroneSimulator VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

# Common sources (Files used by both App and Tests)
set(COMMON_SOURCES
    src/Simulator.cpp
    src/Simulator.h
    src/Observer.h
    src/DroneTelemetry.h
    src/Logger.h
    src/MovementStrategy.h
    src/SimulatorFactory.h
)

# 1. Main Application Executable
add_executable(DroneSimulator 
    src/main.cpp 
    src/MainWindow.cpp 
    src/MainWindow.h
    ${COMMON_SOURCES}
)
target_link_libraries(DroneSimulator PRIVATE Qt6::Widgets)
set_target_properties(DroneSimulator PROPERTIES WIN32_EXECUTABLE ON)

# 2. Test Executable (Console only, no GUI)
add_executable(DroneTests src/tests.cpp ${COMMON_SOURCES})
# We don't need to link Qt Widgets for tests if they don't use GUI classes