#include <iostream>
#include <cassert>
#include <cmath>
#include "DroneTelemetry.h"
#include "SimulatorFactory.h"
#include "Logger.h"

// Mock Observer to verify updates
class MockObserver : public Observer {
public:
    DroneTelemetry lastData;
    bool updated = false;

    void onDataUpdated(const DroneTelemetry& data) override {
        lastData = data;
        updated = true;
    }
};

void test_singleton_logger() {
    std::cout << "Running test_singleton_logger..." << std::endl;
    Logger& log1 = Logger::getInstance();
    Logger& log2 = Logger::getInstance();
    // Verify memory addresses are identical
    assert(&log1 == &log2); 
    std::cout << "PASS" << std::endl;
}

void test_observer_pattern() {
    std::cout << "Running test_observer_pattern..." << std::endl;
    DroneModel model;
    MockObserver mockObs;
    
    model.addObserver(&mockObs);
    
    DroneTelemetry newData;
    newData.battery = 50.0;
    model.updateTelemetry(newData);

    assert(mockObs.updated == true);
    assert(std::abs(mockObs.lastData.battery - 50.0) < 0.001);
    std::cout << "PASS" << std::endl;
}

void test_factory_creation() {
    std::cout << "Running test_factory_creation..." << std::endl;
    DroneModel model;
    auto sim = SimulatorFactory::createSimulator(model, BehaviorType::HOVER);
    assert(sim != nullptr);
    std::cout << "PASS" << std::endl;
}

int main() {
    std::cout << "--- STARTING UNIT TESTS ---" << std::endl;
    test_singleton_logger();
    test_observer_pattern();
    test_factory_creation();
    std::cout << "--- ALL TESTS PASSED ---" << std::endl;
    return 0;
}