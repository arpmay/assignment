#ifndef OBSERVER_H
#define OBSERVER_H

#include <string>

struct DroneTelemetry; // forward declaration to avoid circular dependency


// Abstract base classes


// anyone who cares about DroneTelemetry data is an observer
// when new data is available, onDataUpdated is called
class Observer {
public:
    virtual ~Observer() = default;
    virtual void onDataUpdated(const DroneTelemetry& data) = 0;
};


// anyone who publishes data is a subject. we'll make drone publisher from this
class Subject {
public:
    virtual ~Subject() = default;
    virtual void addObserver(Observer* observer) = 0;
    virtual void removeObserver(Observer* observer) = 0;
    virtual void notifyObservers() = 0;
};

#endif