#ifndef LOGGER_H
#define LOGGER_H

#include <string>
#include <iostream>
#include <fstream>
#include <mutex>


// Implementation of singleton Logger class.
class Logger {
public:
    static Logger& getInstance() {
        static Logger instance;
        return instance;
    }

    Logger(const Logger&) = delete; // ensures duplicate logger can't be created from current logger.
    void operator=(const Logger&) = delete; // ensure logger can't be assigned to new logger object

    void log(const std::string& message) {
        std::lock_guard<std::mutex> lock(mtx); // ensures two thread don't write to cout at once
        std::cout << "[LOG]: " << message << std::endl;
    }

private:
    Logger() {} // private constructor so new Logger() can't be used
    std::mutex mtx;
};

#endif