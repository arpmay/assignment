#ifndef DRONETELEMETRY_H
#define DRONETELEMETRY_H

#include "Observer.h"
#include <vector>
#include <algorithm>
#include <string>
#include <mutex>


// concrete definition of DroneTelemetry struct, used to pass around drone telemetry data
struct DroneTelemetry {
    std::string id;
    double latitude;
    double longitude;
    double altitude;
    double heading;
    double speed;
    double battery;
    std::string gpsStatus;
};


// the drone data model, used to safely give access to drone data to UI and simulation
class DroneModel : public Subject {
private:
    std::vector<Observer*> observers;
    DroneTelemetry data;

    // mutable allows the lock to be used in getData() function
    mutable std::mutex mtx;

public:
    DroneModel() {
        data = {"drone_001", 37.7749, -122.4194, 10.0, 0.0, 5.0, 100.0, "3D Fix"}; // initialized with random valid values
    }

    void addObserver(Observer* observer) override {
        std::lock_guard<std::mutex> lock(mtx);
        observers.push_back(observer);
    }

    void removeObserver(Observer* observer) override {
        std::lock_guard<std::mutex> lock(mtx);
        observers.erase(std::remove(observers.begin(), observers.end(), observer), observers.end());
    }

    // calls onDataUpdated of each registered observer and passes fresh data 
    void notifyObservers() override {
        for (Observer* obs : observers) {
            obs->onDataUpdated(getData());
        }
    }

    // used by external users to update the drone data
    void updateTelemetry(const DroneTelemetry& newData) {
        {
            std::lock_guard<std::mutex> lock(mtx);
            data = newData;
        }
        notifyObservers(); // notifyObservers() kept outside to prevent deadlocks
    }
    
    // made const function so any reader can't change the data
    DroneTelemetry getData() const {
        std::lock_guard<std::mutex> lock(mtx);
        return data;
    }

    std::mutex& getMutex() {return mtx;} // allows mutex reuse
};

#endif