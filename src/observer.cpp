#include "../include/observer.h"
#include <iostream>
#include <fstream>
#include <algorithm>

void Subject::attach(Observer* observer) {
    observers.push_back(observer);
}

void Subject::detach(Observer* observer) {
    auto it = std::remove(observers.begin(), observers.end(), observer);
    observers.erase(it, observers.end());
}

void Subject::notify(const std::string& message) {
    for (Observer* observer : observers) {
        observer->update(message);
    }
}

LoggerObserver::LoggerObserver(const std::string& filename) 
    : logFilename(filename) {}

void LoggerObserver::update(const std::string& message) {
    std::cout << "[LOG] " << message << std::endl;
    std::ofstream logFile(logFilename, std::ios::app);
    if (logFile.is_open()) {
        logFile << message << std::endl;
    }
}

void ScreenObserver::update(const std::string& message) {
    std::cout << "[SCREEN] " << message << std::endl;
}