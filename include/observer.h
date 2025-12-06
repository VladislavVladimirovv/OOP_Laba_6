#ifndef OBSERVER_H
#define OBSERVER_H

#include <string>
#include <vector>

class Observer {
public:
    virtual ~Observer() = default;
    virtual void update(const std::string& message) = 0;
};

class Subject {
private:
    std::vector<Observer*> observers;
    
public:
    virtual ~Subject() = default;
    
    void attach(Observer* observer);
    void detach(Observer* observer);
    void notify(const std::string& message);
};

class LoggerObserver : public Observer {
private:
    std::string logFilename;
    
public:
    explicit LoggerObserver(const std::string& filename = "log.txt");
    ~LoggerObserver() override = default;
    void update(const std::string& message) override;
};

class ScreenObserver : public Observer {
public:
    ScreenObserver() = default;
    void update(const std::string& message) override;
};

#endif