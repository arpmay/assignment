#include "Simulator.h"
#include "Logger.h"
#include <chrono>
#include <cmath>

Simulator::Simulator(DroneModel& model, std::unique_ptr<MovementStrategy> strategy) 
    : model(model), movementStrategy(std::move(strategy)), running(false), failureMode(false) {}

Simulator::~Simulator() {
    stop();
}

void Simulator::setFailureMode(bool active) {
    failureMode = active;
    if (active) Logger::getInstance().log("FAILURE SIMULATION STARTED");
    else Logger::getInstance().log("FAILURE SIMULATION STOPPED");
}

void Simulator::setStrategy(std::unique_ptr<MovementStrategy> newStrategy) {
    std::lock_guard<std::mutex> lock(model.getMutex()); // Reuse model mutex
    movementStrategy = std::move(newStrategy);
    Logger::getInstance().log("Movement Strategy Changed");
}

void Simulator::start() {
    if (running) return;
    running = true;
    Logger::getInstance().log("Simulation Started");
    workerThread = std::thread(&Simulator::runLoop, this);
}

void Simulator::stop() {
    running = false; 
    
    // Only join and log if the thread is actually active
    if (workerThread.joinable()) {
        workerThread.join();
        Logger::getInstance().log("Simulation Stopped");
    }
}

void Simulator::runLoop() {
    DroneTelemetry currentData = model.getData();
    
    while (running) {
        std::this_thread::sleep_for(std::chrono::milliseconds(500));

        // Check Battery First ---
        if (currentData.battery > 0) {
            // 1. ALIVE: Normal Movement
            if (movementStrategy) {
                movementStrategy->updatePosition(currentData);
            }

            // 2. Handle Battery Drain & Failure Mode
            if (failureMode) {
                currentData.gpsStatus = "No Fix";
                currentData.battery -= 5.0; // Fast drain
            } else {
                currentData.gpsStatus = "3D Fix";
                currentData.battery -= 0.1; // Normal drain
            }

        } else {
            // 3. DEAD: Shutdown physics
            currentData.battery = 0.0;
            currentData.speed = 0.0;      // No propulsion
            
            // Gravity: Drone falls to ground
            if (currentData.altitude > 0) {
                currentData.altitude -= 2.0; 
                if (currentData.altitude < 0) currentData.altitude = 0;
            }
            
            // Note: Latitude, Longitude, and Heading do NOT update here,
            // so the drone "freezes" horizontally.
        }

        // Clamp values just in case
        if (currentData.battery < 0) currentData.battery = 0;

        model.updateTelemetry(currentData);
    }
}