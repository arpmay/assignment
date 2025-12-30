# Real-Time Drone Telemetry Simulator

A desktop GUI application built with C++ and Qt (Widgets) that simulates and displays real-time telemetry data from a drone. The system is multithreaded and demonstrates key software design patterns.

## Features
* **Real-Time Simulation:** Updates telemetry (Latitude, Longitude, Altitude, etc.) every 500ms.
* **Multithreaded:** Uses a dedicated worker thread for simulation logic to keep the UI responsive.
* **Design Patterns:** Implements Observer, Factory, Strategy, and Singleton patterns.
* **Failure Simulation:** Toggle button to simulate GPS loss and rapid battery drain.

## Build Instructions (CMake)

### Prerequisites
* C++17 compliant compiler (GCC, Clang, or MSVC)
* CMake (Version 3.16 or higher)
* Qt6 (Widgets module)

### Building the Project
1.  Open a terminal in the project root directory.
2.  Create a build directory:
    ```bash
    mkdir build
    cd build
    ```
3.  Run CMake:
    ```bash
    cmake ..
    ```
4.  Compile the code:
    ```bash
    make
    ```

### Running the Application
* **Simulator:** Run `./DroneSimulator`
* **Unit Tests:** Run `./DroneTests`

## Design Patterns Used

| Pattern | Role in Project | Implementation Details |
| :--- | :--- | :--- |
| **Observer** | UI Updates | The `MainWindow` subscribes to the `DroneModel`. When telemetry data changes, `DroneModel` notifies `MainWindow` automatically. |
| **Factory** | Object Creation | `SimulatorFactory` encapsulates the creation of the `Simulator` and its initial behaviors, hiding complexity from `main.cpp`. |
| **Strategy** | Movement Logic | The `MovementStrategy` interface allows swapping between behaviors (e.g., `RandomWalkStrategy` vs `HoverStrategy`) dynamically. |
| **Singleton** | Logging | The `Logger` class ensures a single logging instance is accessible globally across all threads. |

## File Structure
```text
DroneSimulator/
├── src/
│   ├── DroneTelemetry.h    # Data model & Subject interface
│   ├── Logger.h            # Singleton Logger
│   ├── main.cpp            # Entry point
│   ├── MainWindow.cpp      # GUI Implementation
│   ├── MainWindow.h        # GUI Header
│   ├── MovementStrategy.h  # Strategy Pattern classes
│   ├── Observer.h          # Observer Interface
│   ├── Simulator.cpp       # Worker thread logic
│   ├── Simulator.h         # Simulator Header
│   ├── SimulatorFactory.h  # Factory Pattern
│   └── tests.cpp           # Unit Tests
└── CMakeLists.txt          # Build configuration
