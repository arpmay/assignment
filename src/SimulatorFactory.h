#ifndef SIMULATORFACTORY_H
#define SIMULATORFACTORY_H

#include "Simulator.h"
#include "MovementStrategy.h"
#include <memory>

enum class BehaviorType {
    HOVER,
    RANDOM_WALK
};

class SimulatorFactory {
public:
    static std::unique_ptr<Simulator> createSimulator(DroneModel& model, BehaviorType type) {
        std::unique_ptr<MovementStrategy> strategy;

        switch (type) {
            case BehaviorType::HOVER:
                strategy = std::make_unique<HoverStrategy>();
                break;
            case BehaviorType::RANDOM_WALK:
                strategy = std::make_unique<RandomWalkStrategy>();
                break;
        }

        return std::make_unique<Simulator>(model, std::move(strategy));
    }
};

#endif