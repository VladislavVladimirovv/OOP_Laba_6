#include "observer.h"
#include <gtest/gtest.h>
#include <fstream>
#include <sstream>

class TestObserver : public Observer {
public:
    std::vector<std::string> messages;
    
    void update(const std::string& message) override {
        messages.push_back(message);
    }
};

TEST(ObserverTest, SubjectAttachDetach) {
    Subject subject;
    TestObserver observer1, observer2;
    
    subject.attach(&observer1);
    subject.attach(&observer2);
    
    subject.notify("Тест 1");
    EXPECT_EQ(observer1.messages.size(), 1);
    EXPECT_EQ(observer2.messages.size(), 1);
    
    subject.detach(&observer1);
    subject.notify("Тест 2");
    
    EXPECT_EQ(observer1.messages.size(), 1); 
    EXPECT_EQ(observer2.messages.size(), 2); 
}

TEST(ObserverTest, MultipleNotifications) {
    Subject subject;
    TestObserver observer;
    
    subject.attach(&observer);
    
    subject.notify("Сообщение 1");
    subject.notify("Сообщение 2");
    subject.notify("Сообщение 3");
    
    EXPECT_EQ(observer.messages.size(), 3);
    EXPECT_EQ(observer.messages[0], "Сообщение 1");
    EXPECT_EQ(observer.messages[1], "Сообщение 2");
    EXPECT_EQ(observer.messages[2], "Сообщение 3");
}

TEST(ObserverTest, LoggerObserverCreatesFile) {
    LoggerObserver logger("test_log.txt");
    
    std::remove("test_log.txt");
    
    logger.update("Тестовое сообщение");
    
    std::ifstream file("test_log.txt");
    EXPECT_TRUE(file.is_open());
    
    std::string line;
    std::getline(file, line);
    EXPECT_EQ(line, "Тестовое сообщение");
    
    file.close();
    std::remove("test_log.txt");
}

TEST(ObserverTest, LoggerObserverAppends) {
    LoggerObserver logger("test_log2.txt");
    
    std::remove("test_log2.txt");
    
    logger.update("Первое сообщение");
    logger.update("Второе сообщение");
    logger.update("Третье сообщение");
    
    std::ifstream file("test_log2.txt");
    std::string line;
    
    std::getline(file, line);
    EXPECT_EQ(line, "Первое сообщение");
    
    std::getline(file, line);
    EXPECT_EQ(line, "Второе сообщение");
    
    std::getline(file, line);
    EXPECT_EQ(line, "Третье сообщение");
    
    file.close();
    std::remove("test_log2.txt");
}

TEST(ObserverTest, ScreenObserver) {
    ScreenObserver screen;
    
    screen.update("Тестовое сообщение на экран");
    SUCCEED();
}