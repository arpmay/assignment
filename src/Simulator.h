#ifndef SIMULATOR_H
#define SIMULATOR_H

#include "DroneTelemetry.h"
#include "MovementStrategy.h"
#include <thread>
#include <atomic>
#include <memory>

class Simulator {
public:
    Simulator(DroneModel& model, std::unique_ptr<MovementStrategy> strategy);
    ~Simulator();

    void start();
    void stop();
    void setStrategy(std::unique_ptr<MovementStrategy> newStrategy);

    void setFailureMode(bool active);

private:
    DroneModel& model;
    std::unique_ptr<MovementStrategy> movementStrategy;
    std::atomic<bool> running;
    
    std::atomic<bool> failureMode; 
    
    std::thread workerThread;
    void runLoop();
};

#endif