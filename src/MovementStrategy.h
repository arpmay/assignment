#ifndef MOVEMENTSTRATEGY_H
#define MOVEMENTSTRATEGY_H

#include "DroneTelemetry.h"
#include <cstdlib>

class MovementStrategy {
public:
    virtual ~MovementStrategy() = default;
    virtual void updatePosition(DroneTelemetry& data) = 0;
};

// Strategy 1: Random walk
class RandomWalkStrategy : public MovementStrategy {
public:
    void updatePosition(DroneTelemetry& data) override {
        data.latitude += (std::rand() % 10 - 5) * 0.0001; 
        data.longitude += (std::rand() % 10 - 5) * 0.0001;
        data.speed = 10.0 + (std::rand() % 5);
        data.heading += (std::rand() % 10 - 5);
    }
};

// Strategy 2: Hover
class HoverStrategy : public MovementStrategy {
public:
    void updatePosition(DroneTelemetry& data) override {
        // small changes to simulate wind and sensor noise
        data.latitude += (std::rand() % 3 - 1) * 0.000001; 
        data.longitude += (std::rand() % 3 - 1) * 0.000001;
        data.speed = 0.0; // speed is zero while hovering
    }
};

#endif